#include "Workshop.h"
#include "OfflineMode.h"
#include "OfflineRules.h"

#include <Actor/Player.h>
#include <Exd/ExdData.h>
#include <Inventory/Item.h>
#include <Manager/PlayerMgr.h>
#include <Logging/Logger.h>
#include <Network/Util/PacketUtil.h>
#include <Service.h>
#include <Util/Util.h>
#include <Util/UtilMath.h>

#include <algorithm>
#include <fstream>
#include <map>
#include <nlohmann/json.hpp>
#include <sstream>

namespace Sapphire::World::Workshop
{
  namespace
  {
    struct Node
    {
      uint16_t territory;
      uint32_t base;
      Common::Vector3 position;
    };

    struct Activity
    {
      uint64_t ready = 0;
      uint64_t nextHint = 0;
      std::map< uint32_t, uint64_t > depleted;
      std::map< uint32_t, uint8_t > strikes;
    };

    std::unordered_map< uint32_t, Activity > activities;

    Data::ExdData& exd()
    {
      return Common::Service< Data::ExdData >::ref();
    }

    std::string name( uint32_t id )
    {
      auto pItem = exd().getRow< Excel::Item >( id );
      return pItem ? pItem->getString( pItem->data().Text.SGL ) : std::to_string( id );
    }

    void reply( Entity::Player& player, const std::string& text )
    {
      Logger::debug( "Workshop: {}", text );
      Network::Util::Packet::sendChat( player, Common::ChatType::SystemMessage, text );
    }

    uint32_t stock( Entity::Player& player, uint32_t id )
    {
      uint32_t count = 0;
      for( const auto& [ bag, slot ] : player.getSlotsOfItemsInInventory( id ) )
      {
        auto pItem = player.getItemAt( bag, slot );
        if( pItem && !pItem->isHq() )
          count += pItem->getStackSize();
      }
      return count;
    }

    void company( Entity::Player& player, const std::string& option )
    {
      const auto gc = player.getGc();
      if( !gc || gc > player.getGcRankArray().size() )
        return reply( player, "Enlist in a Grand Company first." );

      const auto rank = player.getGcRankArray()[ gc - 1 ];
      const auto currency = static_cast< Common::CurrencyType >( Common::StormSeal + gc - 1 );
      const auto balance = player.getCurrency( currency );
      // Further promotions require hunting log and mission checks.
      constexpr uint32_t promotions[] = { 0, 2000, 3000, 4000 };
      constexpr uint32_t issuanceCost = 200;
      constexpr uint32_t issuances[] = { 6017, 6018, 6019 };
      const auto item = issuances[ gc - 1 ];

      if( option == "issuance" )
      {
        if( !rank || player.hasMount( 1 ) || stock( player, item ) )
          return reply( player, "You cannot purchase another chocobo issuance." );
        if( balance < issuanceCost )
          return reply( player, "You need 200 company seals for a chocobo issuance." );
        if( !player.addItem( item ) )
          return reply( player, "Make room in your inventory first." );
        player.removeCurrency( currency, issuanceCost );
        return reply( player, "Purchased " + name( item ) + "." );
      }

      if( option == "promote" )
      {
        if( !rank || rank >= std::size( promotions ) )
          return reply( player, "No further seal-only promotions are available." );
        if( balance < promotions[ rank ] )
          return reply( player, "Promotion requires " + std::to_string( promotions[ rank ] ) + " company seals." );
        player.removeCurrency( currency, promotions[ rank ] );
        player.setGrandCompanyRankAt( gc - 1, rank + 1 );
        return reply( player, "You have been promoted to rank " + std::to_string( rank + 1 ) + "." );
      }

      reply( player, "Rank " + std::to_string( rank ) + " with " + std::to_string( balance ) +
                     " company seals. Use !company promote or !company issuance." );
    }

    const std::vector< Node >& nodes()
    {
      static const auto list = [] {
        std::vector< Node > result;
        std::ifstream input( "data/xiv_offline/gathering.json" );
        if( !input )
          return result;
        const auto data = nlohmann::json::parse( input );
        for( const auto& row : data )
        {
          const auto& pos = row.at( "position" );
          result.push_back( { row.at( "territory" ), row.at( "base" ), { pos.at( 0 ), pos.at( 1 ), pos.at( 2 ) } } );
        }
        return result;
      }();
      return list;
    }

    void gather( Entity::Player& player, Activity& state, uint32_t item, uint64_t now )
    {
      const Node* nearest = nullptr;
      float distance = 10000.f;
      for( const auto& node : nodes() )
      {
        if( node.territory != player.getTerritoryTypeId() )
          continue;
        auto pBase = exd().getRow< Excel::GatheringPointBase >( node.base );
        if( !pBase || ( pBase->data().Type < 2 ? Common::ClassJob::Miner : Common::ClassJob::Botanist ) != player.getClass() )
          continue;
        const auto range = Common::Util::distance( player.getPos(), node.position );
        if( range < distance )
        {
          nearest = &node;
          distance = range;
        }
      }
      if( !nearest )
        return reply( player, "No gathering points for your current class in this area." );
      if( distance > 12.f )
      {
        const auto delta = nearest->position - player.getPos();
        return reply( player, "Nearest point: " + std::to_string( static_cast< int >( std::abs( delta.x ) ) ) +
          ( delta.x > 0 ? " yalms east, " : " yalms west, " ) +
          std::to_string( static_cast< int >( std::abs( delta.z ) ) ) + ( delta.z > 0 ? " south." : " north." ) );
      }
      if( state.depleted[ nearest->base ] > now )
        return reply( player, "This point is depleted. Try again in a minute." );

      auto pBase = exd().getRow< Excel::GatheringPointBase >( nearest->base );
      std::string options = "Use !gather <item>.";
      for( const auto key : pBase->data().GatheringItemId )
      {
        if( key <= 0 )
          continue;
        auto pRow = exd().getRow< Excel::GatheringItem >( key );
        if( !pRow || pRow->data().ItemId <= 0 || pRow->data().ItemId >= 2000000 )
          continue;
        const auto id = static_cast< uint32_t >( pRow->data().ItemId );
        const auto level = pRow->data().Level;
        options += " " + std::to_string( id ) + " " + name( id ) + " Lv." + std::to_string( level );
        if( item != id )
          continue;
        if( level > player.getLevel() )
          return reply( player, "Your gathering level is too low." );
        if( !player.addItem( id, 1 ) )
          return reply( player, "No room for this item." );
        if( ++state.strikes[ nearest->base ] >= 4 )
        {
          state.strikes[ nearest->base ] = 0;
          state.depleted[ nearest->base ] = now + 60000;
        }
        state.ready = now + 2500;
        Common::Service< Manager::PlayerMgr >::ref().onGainExp( player,
          OfflineRules::scale( level * 20, OfflineRules::get().gatheringExp ) );
        return;
      }
      reply( player, options );
    }

    // The 3.3 Recipe sheet uses a 96-byte row. Read logical columns instead
    // of applying the older 88-byte packed Recipe layout.
    int32_t column( const std::vector< xiv::exd::Field >& fields, size_t index )
    {
      return std::visit( []( auto value ) -> int32_t {
        if constexpr( std::is_integral_v< decltype( value ) > )
          return static_cast< int32_t >( value );
        return 0;
      }, fields.at( index ) );
    }

    struct Recipe
    {
      int job;
      int level;
      uint32_t product;
      uint32_t quantity;
      std::map< uint32_t, uint32_t > materials;
    };

    const std::map< uint32_t, Recipe >& catalogue()
    {
      static const auto list = [] {
        std::map< uint32_t, Recipe > result;
        auto& sheet = exd().getExdData()->get_category( "Recipe" ).get_data( xiv::exd::Language::en );
        for( const auto& [ key, row ] : sheet.get_rows() )
        {
          if( !key || row.size() != 42 )
            continue;
          const auto level = column( row, 2 );
          const auto product = column( row, 3 );
          const auto quantity = column( row, 4 );
          if( level < 1 || level > 30 || product <= 0 || quantity <= 0 ||
              column( row, 25 ) || column( row, 26 ) || column( row, 32 ) || column( row, 33 ) || column( row, 34 ) )
            continue;

          Recipe recipe{ column( row, 1 ) + static_cast< int >( Common::ClassJob::Carpenter ), level,
                         static_cast< uint32_t >( product ), static_cast< uint32_t >( quantity ), {} };
          for( size_t i = 5; i < 21; i += 2 )
            if( column( row, i ) > 0 && column( row, i + 1 ) > 0 )
              recipe.materials[ column( row, i ) ] += column( row, i + 1 );
          for( size_t i : { 21, 23 } )
            if( column( row, i ) >= 0 && column( row, i + 1 ) > 0 )
              recipe.materials[ column( row, i ) + 2 ] += column( row, i + 1 );

          if( !recipe.materials.empty() )
            result.emplace( key, std::move( recipe ) );
        }
        return result;
      }();
      return list;
    }

    void craft( Entity::Player& player, Activity& state, uint32_t id, uint64_t now, uint32_t page )
    {
      std::map< uint32_t, uint32_t > recipes;
      for( const auto& [ key, recipe ] : catalogue() )
      {
        const auto& [ job, level, product, quantity, materials ] = recipe;
        if( ( id && id != key ) || static_cast< int >( player.getClass() ) != job || level > player.getLevel() )
          continue;
        if( !id )
        {
          recipes.emplace( key, product );
          continue;
        }

        auto pProduct = exd().getRow< Excel::Item >( product );
        if( !pProduct || quantity > pProduct->data().StackMax ||
            !player.canReceiveItems( { { product, quantity } } ) )
          return reply( player, "Make room for the result first." );
        for( const auto& [ material, count ] : materials )
          if( stock( player, material ) < count )
            return reply( player, "Requires " + std::to_string( count ) + " " + name( material ) + " (normal quality)." );

        std::map< uint32_t, uint32_t > spent;
        for( const auto& [ material, count ] : materials )
        {
          if( !player.removeItem( material, count ) )
            break;
          spent[ material ] = count;
        }
        if( spent.size() != materials.size() || !player.addItem( product, quantity ) )
        {
          for( const auto& [ material, count ] : spent )
            player.addItem( material, count );
          return reply( player, "Synthesis cancelled." );
        }
        state.ready = now + 3000;
        Common::Service< Manager::PlayerMgr >::ref().onGainExp( player,
          OfflineRules::scale( level * 45, OfflineRules::get().craftingExp ) );
        return;
      }
      if( id || recipes.empty() )
        return reply( player, "No matching recipe for your current class and level." );

      constexpr size_t pageSize = 4;
      const auto pages = ( recipes.size() + pageSize - 1 ) / pageSize;
      page = std::clamp< uint32_t >( page, 1, static_cast< uint32_t >( pages ) );
      auto it = std::next( recipes.begin(), ( page - 1 ) * pageSize );
      std::string options = "Recipes " + std::to_string( page ) + "/" + std::to_string( pages ) +
                            ". Use !recipes <page> or !craft <recipe>.";
      for( size_t i = 0; i < pageSize && it != recipes.end(); ++i, ++it )
        options += " " + std::to_string( it->first ) + " " + name( it->second );
      reply( player, options );
    }

    void refresh( Entity::Player& player )
    {
      player.calculateStats();
      player.sendGearInventory();
      Network::Util::Packet::sendBaseParams( player );
      Network::Util::Packet::sendHudParam( player );
    }

    void repair( Entity::Player& player, bool confirm )
    {
      uint32_t cost = 0;
      std::vector< ItemPtr > pieces;
      for( uint16_t slot = 0; slot < Common::SoulCrystal; ++slot )
      {
        auto pPiece = player.getItemAt( Common::GearSet0, slot );
        if( !pPiece || pPiece->getDurability() >= 30000 )
          continue;
        pieces.push_back( pPiece );
        cost += 1 + ( 30000 - pPiece->getDurability() ) * pPiece->getItemLevel() / 15000;
      }
      if( !cost )
        return reply( player, "All equipped gear is in good condition." );
      if( !confirm )
        return reply( player, "Repair all equipped gear for " + std::to_string( cost ) + " gil with !repair all." );
      if( player.getCurrency( Common::CurrencyType::Gil ) < cost )
        return reply( player, "Insufficient gil for repairs." );
      player.removeCurrency( Common::CurrencyType::Gil, cost );
      for( auto& pPiece : pieces )
      {
        pPiece->setDurability( 30000 );
        player.writeItem( pPiece );
      }
      refresh( player );
    }

    void meld( Entity::Player& player, uint32_t slot, uint32_t material )
    {
      auto pGear = slot < Common::SoulCrystal ? player.getItemAt( Common::GearSet0, slot ) : nullptr;
      if( !pGear || !material || !stock( player, material ) )
        return reply( player, "Use !meld <equipped slot 0-12> <materia item ID> with materia from your bags." );
      auto pRow = exd().getRow< Excel::Item >( pGear->getId() );
      // In 3.3 the field labelled MateriaEffectOnlyInPvP is set on ordinary
      // crafted gear as well. Use the actual socket count and PvP rank.
      if( !pRow || !pRow->data().MateriaSocket || pRow->data().EquipPvPRank )
        return reply( player, "This item cannot be melded here." );
      auto& sockets = pGear->materia;
      const auto count = std::min< size_t >( sockets.size(), pRow->data().MateriaSocket );
      auto end = sockets.begin() + count;
      auto socket = std::find_if( sockets.begin(), end, []( const auto& value ) { return !value.type; } );
      if( socket == end )
        return reply( player, "No free materia sockets." );
      static const auto materia = exd().getRows< Excel::Materia >();
      for( const auto& [ type, pMateria ] : materia )
      {
        if( !type || !pMateria || !pMateria->data().Param )
          continue;
        for( uint8_t grade = 0; grade < 5; ++grade )
        {
          if( pMateria->data().Item[ grade ] != material || pMateria->data().ParamValue[ grade ] <= 0 )
            continue;
          constexpr uint16_t minimumLevel[] = { 15, 30, 45, 55, 160 };
          if( pGear->getItemLevel() < minimumLevel[ grade ] )
            return reply( player, "The equipment level is too low for this materia." );
          if( !player.removeItem( material, 1 ) )
            return;
          *socket = { static_cast< uint16_t >( type ), grade };
          player.writeItem( pGear );
          refresh( player );
          return;
        }
      }
      reply( player, "That item is not usable materia." );
    }
  }

  namespace
  {
    bool canWork( Entity::Player& player, const Activity& state, uint64_t now )
    {
      return player.isLoadingComplete() && player.isAlive() && !player.isInCombat() && !player.isOccupiedByEvent() &&
             !player.hasAction() && !player.hasCondition( Common::PlayerCondition::BoundByDuty ) && now >= state.ready;
    }

    bool hasTool( Entity::Player& player )
    {
      auto pTool = player.getEquippedWeapon();
      return pTool && pTool->getDurability();
    }
  }

  void startCraft( Entity::Player& player, uint32_t mode, uint32_t recipe, uint32_t count )
  {
    if( !Common::isOfflineSession() || mode == 4 )
      return;

    // 3.3 sends mode, recipe and batch count. Only single synthesis supplies no batch count.
    if( mode || count || !recipe || recipe > UINT16_MAX )
      return reply( player, "Only single synthesis is available." );

    const auto now = Common::Util::getTimeMs();
    auto& state = activities[ player.getId() ];
    if( !canWork( player, state, now ) || !hasTool( player ) )
      return reply( player, "You cannot synthesize right now." );

    craft( player, state, recipe, now, 1 );
  }

  void openGatheringLog( Entity::Player& player )
  {
    if( !Common::isOfflineSession() ||
        ( player.getClass() != Common::ClassJob::Miner && player.getClass() != Common::ClassJob::Botanist ) )
      return;

    const auto now = Common::Util::getTimeMs();
    auto& state = activities[ player.getId() ];
    if( now < state.nextHint || !canWork( player, state, now ) || !hasTool( player ) )
      return;

    state.nextHint = now + 10000;
    gather( player, state, 0, now );
  }

  bool handleCommand( Entity::Player& player, const std::string& message )
  {
    if( !Common::isOfflineSession() || message.empty() || message.front() != '!' )
      return false;
    std::istringstream input( message );
    std::string command;
    input >> command;
    if( command != "!gather" && command != "!craft" && command != "!recipes" &&
        command != "!repair" && command != "!meld" && command != "!company" )
      return false;
    const auto now = Common::Util::getTimeMs();
    auto& state = activities[ player.getId() ];
    if( !canWork( player, state, now ) )
    {
      reply( player, "You cannot do that right now." );
      return true;
    }
    if( command == "!company" )
    {
      std::string option;
      input >> option;
      company( player, option );
      return true;
    }
    if( command == "!repair" )
    {
      std::string mode;
      input >> mode;
      repair( player, mode == "all" );
      return true;
    }
    uint32_t id = 0;
    input >> id;
    if( command == "!meld" )
    {
      uint32_t item = 0;
      input >> item;
      meld( player, id, item );
    }
    else if( !hasTool( player ) )
      reply( player, "Equip a working tool first." );
    else if( command == "!gather" )
      gather( player, state, id, now );
    else if( player.getClass() >= Common::ClassJob::Carpenter && player.getClass() <= Common::ClassJob::Culinarian )
      craft( player, state, command == "!recipes" ? 0 : id, now, command == "!recipes" ? id : 1 );
    else
      reply( player, "Switch to a crafting class first." );
    return true;
  }

  void wear( Entity::Player& player )
  {
    if( !Common::isOfflineSession() || !player.isConnected() )
      return;
    bool changed = false;
    for( uint16_t slot = 0; slot < Common::SoulCrystal; ++slot )
    {
      auto pPiece = player.getItemAt( Common::GearSet0, slot );
      if( !pPiece || !pPiece->getDurability() )
        continue;
      pPiece->setDurability( pPiece->getDurability() > 300 ? pPiece->getDurability() - 300 : 0 );
      player.writeItem( pPiece );
      changed = true;
    }
    if( changed )
      refresh( player );
  }

  void logout( Entity::Player& player )
  {
    activities.erase( player.getId() );
  }
}
