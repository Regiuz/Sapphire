#include "Workshop.h"
#include "Spiritbond.h"
#include "FreeCompany/FcBonuses.h"
#include "OfflineMode.h"
#include "OfflineRules.h"
#include "Quest/Ixal.h"

#include <Actor/Player.h>
#include <Exd/ExdData.h>
#include <Inventory/Item.h>
#include <Manager/PlayerMgr.h>
#include <Manager/ShopMgr.h>
#include <Logging/Logger.h>
#include <Network/Util/PacketUtil.h>
#include <Service.h>
#include <Util/Util.h>
#include <Util/UtilMath.h>
#include <WorldServer.h>

#include <algorithm>
#include <fstream>
#include <filesystem>
#include <set>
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
      uint8_t attempts = 4;
    };

    struct Activity
    {
      uint64_t ready = 0;
      uint64_t nextHint = 0;
      // Node templates are shared by multiple distinct positions.
      std::map< const Node*, uint64_t > depleted;
      std::map< const Node*, uint8_t > strikes;
      std::set< uint32_t > completed;
      bool loaded{ false };
      uint32_t recipe{ 0 };
      uint32_t remaining{ 0 };
      uint64_t territory{ 0 };
      Common::Vector3 origin{};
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
      auto& shops = Common::Service< Manager::ShopMgr >::ref();
      constexpr uint32_t issuanceCost = 200;
      constexpr uint32_t issuances[] = { 6017, 6018, 6019 };
      const auto item = issuances[ gc - 1 ];

      if( option == "issuance" )
      {
        if( !rank || player.hasMount( 1 ) || stock( player, item ) )
          return reply( player, "You cannot purchase another chocobo issuance." );
        if( balance < issuanceCost )
          return reply( player, "You need 200 company seals for a chocobo issuance." );
        // The issuance is subrow 6 in the first materiel category of each company.
        if( shops.exchangeSeals( player, 0x160000 + gc, 1 + 9 * ( gc - 1 ), 6, item, 1, issuanceCost ) !=
            Manager::ShopMgr::ExchangeResult::Success )
          return reply( player, "Make room in your inventory first." );
        return reply( player, "Purchased " + name( item ) + "." );
      }

      if( option == "promote" )
      {
        if( !shops.promote( player ) )
        {
          auto current = exd().getRow< Excel::GrandCompanyRank >( rank );
          if( current && rank < 9 && balance < current->data().NextCS )
            return reply( player, "Promotion requires " + std::to_string( current->data().NextCS ) + " company seals." );
          return reply( player, "Talk to your personnel officer about promotion requirements." );
        }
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
        // The offline locations identify a base, not an individual handler.
        // Prefer territory-specific rows and only use an unambiguous count.
        using Key = std::pair< int32_t, int32_t >;
        std::map< Key, uint8_t > counts;
        for( const auto& [ id, node ] : exd().getRows< Excel::GatheringPoint >() )
        {
          const auto& point = node->data();
          if( !point.Count )
            continue;
          auto [ it, added ] = counts.emplace( Key{ point.AreaId, point.BaseId }, point.Count );
          if( !added && it->second != point.Count )
            it->second = 0;
        }
        const auto data = nlohmann::json::parse( input );
        for( const auto& row : data )
        {
          const auto& pos = row.at( "position" );
          result.push_back( { row.at( "territory" ), row.at( "base" ), { pos.at( 0 ), pos.at( 1 ), pos.at( 2 ) } } );
          auto& node = result.back();
          auto found = counts.find( { node.territory, node.base } );
          if( found == counts.end() )
            found = counts.find( { 1, node.base } );
          if( found != counts.end() && found->second )
            node.attempts = found->second;
        }
        return result;
      }();
      return list;
    }

    void gather( Entity::Player& player, Activity& state, uint32_t item, uint64_t now )
    {
      // What's in the Dish uses the Rhotano Privateer forecastle. FishingSpot
      // 107 on map 17 is (1950, 1100) with a 100% scale and no offset.
      if( ( !item || item == 2001889 ) && player.getClass() == Common::ClassJob::Fisher &&
          player.getTerritoryTypeId() == 137 )
      {
        auto quest = player.getQuest( 67662 - 65536 );
        if( quest && quest->getSeq() == 1 )
        {
          if( Common::Util::distance( player.getPos(), { 926.f, 21.f, 76.f } ) > 40.f )
            return reply( player, "Fish from the bow of the Rhotano privateer." );
          quest->setUI8BH( 1 );
          quest->setSeq( 255 );
          player.updateQuest( *quest );
          state.ready = now + 2500;
          return reply( player, "You caught a fresh haddock. Return to Espan." );
        }
      }

      for( const auto& request : Ixal::requests )
      {
        if( request.job != player.getClass() || ( item && item != request.item && item != request.second ) )
          continue;
        auto quest = player.getQuest( request.quest );
        if( !quest || quest->getSeq() != request.sequence )
          continue;
        auto marker = exd().getRow< Excel::Level >( request.marker );
        if( !marker || marker->data().TerritoryType != player.getTerritoryTypeId() )
          continue;
        const auto& point = marker->data();
        if( Common::Util::distance( player.getPos(), { point.TransX, point.TransY, point.TransZ } ) > 60.f )
          continue;
        if( !item )
          return reply( player, "Ixal request: !gather " + std::to_string( request.item ) +
                        ( request.second ? " or !gather " + std::to_string( request.second ) : "" ) );
        if( !Ixal::gather( *quest, request, item ) )
          return reply( player, "You have enough of this material." );
        player.updateQuest( *quest );
        state.ready = now + 2500;
        return reply( player, quest->getSeq() == request.sequence ? "Gathered an Ixal quest material." :
                                                                  "Materials gathered. Return to the client." );
      }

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
      if( state.depleted[ nearest ] > now )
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
        if( ++state.strikes[ nearest ] >= nearest->attempts )
        {
          state.strikes[ nearest ] = 0;
          state.depleted[ nearest ] = now + 60000;
        }
        state.ready = now + 2500;
        player.gainSpiritbond( Spiritbond::Activity::Gather, level );
        Common::Service< Manager::PlayerMgr >::ref().onGainExp( player,
          OfflineRules::scale( level * 20, OfflineRules::get().gatheringExp ), Manager::PlayerMgr::ExpSource::Trade );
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
      bool quick;
      bool special;
      bool hq;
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
          if( product <= 0 )
            continue;
          const auto* pIxal = Ixal::recipe( product );
          const bool normal = !pIxal && level >= 1 && level <= 50 && quantity > 0 &&
                              !column( row, 25 ) && !column( row, 26 ) && !column( row, 32 ) &&
                              !column( row, 33 ) && !column( row, 36 ) && !column( row, 39 ) &&
                              !column( row, 40 ) && !column( row, 41 );
          const bool special = pIxal &&
                               column( row, 1 ) >= 0 && column( row, 1 ) < 8 &&
                               column( row, 26 ) == 1056 + column( row, 1 ) &&
                               column( row, 39 ) == static_cast< int32_t >( pIxal->status ) &&
                               column( row, 40 ) == Ixal::Gloves &&
                               column( row, 5 ) == static_cast< int32_t >( pIxal->material ) &&
                               column( row, 6 ) == 1 &&
                               ( ( column( row, 38 ) != 0 ) == pIxal->hq ) &&
                               column( row, 4 ) == 1;
          if( !normal && !special )
            continue;

          Recipe recipe{ column( row, 1 ) + static_cast< int >( Common::ClassJob::Carpenter ), level,
                         static_cast< uint32_t >( product ), static_cast< uint32_t >( quantity ),
                         !special && column( row, 37 ) && !column( row, 34 ) && !column( row, 35 ),
                         special, special && pIxal->hq, {} };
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

    std::string recipeLog( const Entity::Player& player )
    {
      return "../../../local/workshop/" + std::to_string( player.getCharacterId() ) + ".recipes";
    }

    void loadRecipes( const Entity::Player& player, Activity& state )
    {
      if( state.loaded || !player.getCharacterId() )
        return;
      std::ifstream input( recipeLog( player ) );
      uint32_t id;
      while( input >> id )
        state.completed.insert( id );
      state.loaded = true;
    }

    void recordRecipe( const Entity::Player& player, Activity& state, uint32_t id )
    {
      loadRecipes( player, state );
      if( !state.completed.insert( id ).second || !player.getCharacterId() )
        return;
      std::error_code ec;
      std::filesystem::create_directories( std::filesystem::path( recipeLog( player ) ).parent_path(), ec );
      std::ofstream output( recipeLog( player ), std::ios::app );
      if( ec || !( output << id << '\n' ).flush() )
        Logger::error( "Could not save synthesis record for {}", player.getCharacterId() );
    }

    void supply( Entity::Player& player, Activity& state, uint32_t item, uint64_t now )
    {
      auto quest = player.getQuest( 67105 );
      auto marker = exd().getRow< Excel::Level >( 4753815 );
      if( !quest || quest->getSeq() != 1 || !marker || player.getTerritoryTypeId() != marker->data().TerritoryType )
        return reply( player, "Take Deliverance to the Ehcatl Nine foreman first." );
      const auto& spot = marker->data();
      if( Common::Util::distance( player.getPos(), { spot.TransX, spot.TransY, spot.TransZ } ) > 8.f )
        return reply( player, "Move closer to the Ehcatl Nine foreman." );

      loadRecipes( player, state );
      for( const auto& [ id, recipe ] : catalogue() )
      {
        if( recipe.special || recipe.product != item || !state.completed.count( id ) )
          continue;
        if( !stock( player, item ) || !player.removeItem( item, 1 ) )
          return reply( player, "You need a normal-quality " + name( item ) + "." );
        // Offline quota. One explicit donation earns at least ten points.
        const auto points = std::min( 100, quest->getUI8A() + std::max( 10, recipe.level ) );
        quest->setUI8A( static_cast< uint8_t >( points ) );
        if( points == 100 )
          quest->setSeq( 255 );
        player.updateQuest( *quest );
        state.ready = now + 1000;
        return reply( player, "Delivered " + name( item ) + ". Quota " + std::to_string( points ) + "/100." );
      }
      reply( player, "Use !supply <item ID> to donate one normal-quality item from a recipe you have crafted." );
    }

    bool quickSynthesisUnlocked( const Entity::Player& player )
    {
      for( int job = static_cast< int >( Common::ClassJob::Carpenter ); job <= static_cast< int >( Common::ClassJob::Culinarian ); ++job )
        if( player.getLevelForClass( static_cast< Common::ClassJob >( job ) ) >= 10 )
          return true;
      return false;
    }

    void craft( Entity::Player& player, Activity& state, uint32_t id, uint64_t now, uint32_t page )
    {
      std::map< uint32_t, uint32_t > recipes;
      for( const auto& [ key, recipe ] : catalogue() )
      {
        const auto& [ job, level, product, quantity, quick, special, hq, materials ] = recipe;
        if( ( id && id != key ) || static_cast< int >( player.getClass() ) != job || level > player.getLevel() )
          continue;
        if( !id )
        {
          recipes.emplace( key, product );
          continue;
        }

        if( special )
        {
          const auto* pIxal = Ixal::recipe( product );
          if( !pIxal || !Ixal::canCraft( player, *pIxal ) )
            return reply( player, "You cannot synthesize this Ixali recipe right now." );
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
        if( spent.size() != materials.size() || !player.addItem( product, quantity, hq ) )
        {
          for( const auto& [ material, count ] : spent )
            player.addItem( material, count );
          return reply( player, "Synthesis cancelled." );
        }
        recordRecipe( player, state, id );
        player.gainSpiritbond( Spiritbond::Activity::Craft, pProduct->data().Level );
        state.ready = now + 3000;
        Common::Service< Manager::PlayerMgr >::ref().onGainExp( player,
          OfflineRules::scale( level * 45, OfflineRules::get().craftingExp ), Manager::PlayerMgr::ExpSource::Trade );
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

    constexpr uint32_t fullCondition = 30000;

    uint32_t menderPrice( const Excel::Item& item, uint16_t durability )
    {
      // The 3.3 client rounds each piece up before summing the quote.
      constexpr uint32_t prices[]{ 10, 30, 60, 120, 200, 300 };
      const auto band = std::min< size_t >( item.EquipLevel ? ( item.EquipLevel - 1 ) / 10 : 0, std::size( prices ) - 1 );
      return ( prices[ band ] * ( fullCondition - durability ) + fullCondition - 1 ) / fullCondition;
    }

    bool hasCraftLevel( const Entity::Player& player, const Excel::Item& item, uint8_t allowance )
    {
      if( item.Repair < static_cast< uint8_t >( Common::ClassJob::Carpenter ) ||
          item.Repair > static_cast< uint8_t >( Common::ClassJob::Culinarian ) )
        return false;

      const auto level = player.getLevelForClass( static_cast< Common::ClassJob >( item.Repair ) );
      return level && level + allowance >= item.EquipLevel;
    }

    bool useDarkMatter( Entity::Player& player, const Excel::Item& item )
    {
      if( !hasCraftLevel( player, item, 10 ) )
        return false;
      constexpr int32_t grades[]{ 5594, 5595, 5596, 5597, 5598, 10386 };
      auto it = std::find( std::begin( grades ), std::end( grades ), item.RepairItem );
      for( ; it != std::end( grades ); ++it )
        if( stock( player, *it ) && player.removeItem( *it, 1 ) )
          return true;
      return false;
    }

    void repair( Entity::Player& player, bool confirm, bool self = false, uint32_t selected = Common::SoulCrystal )
    {
      uint32_t cost = 0;
      std::vector< ItemPtr > pieces;
      for( uint16_t slot = 0; slot < Common::SoulCrystal; ++slot )
      {
        auto pPiece = player.getItemAt( Common::GearSet0, slot );
        if( ( selected != Common::SoulCrystal && selected != slot ) || !pPiece || pPiece->getDurability() >= fullCondition )
          continue;
        const auto pItem = exd().getRow< Excel::Item >( pPiece->getId() );
        if( !pItem || !pItem->data().RepairItem || !pItem->data().Repair || !pItem->data().Slot )
          continue;
        if( self && ( !confirm || !useDarkMatter( player, pItem->data() ) ) )
          continue;
        pieces.push_back( pPiece );
        cost += menderPrice( pItem->data(), pPiece->getDurability() );
      }
      if( !cost )
        return reply( player, self ? "No damaged equipment can be repaired with your skills and dark matter." :
                                     "All equipped gear is in good condition." );
      if( !confirm )
        return reply( player, "Repair all equipped gear for " + std::to_string( cost ) + " gil with !repair all." );
      if( !self )
      {
        if( player.getCurrency( Common::CurrencyType::Gil ) < cost )
          return reply( player, "Insufficient gil for repairs." );
        player.removeCurrency( Common::CurrencyType::Gil, cost );
      }
      for( auto& pPiece : pieces )
      {
        pPiece->setDurability( static_cast< uint16_t >( fullCondition + ( self ? pPiece->getDurability() : 0 ) ) );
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
      if( !pRow || !pRow->data().MateriaSocket || pRow->data().EquipPvPRank )
        return reply( player, "This item cannot be melded here." );
      if( !player.hasReward( Common::UnlockEntry::MateriaMelding ) )
        return reply( player, "Complete Waking the Spirit to unlock materia melding." );
      if( !hasCraftLevel( player, pRow->data(), 0 ) )
        return reply( player, "The corresponding crafting class must reach the equipment level." );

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
          // Before Stormblood a higher grade of carbonized matter could substitute.
          constexpr uint32_t catalysts[]{ 5599, 5600, 5601, 5602, 5603 };
          auto catalyst = std::find_if( std::begin( catalysts ) + grade, std::end( catalysts ), [ & ]( uint32_t id ) {
            return stock( player, id ) != 0;
          } );
          if( catalyst == std::end( catalysts ) )
            return reply( player, "Requires grade " + std::to_string( grade + 1 ) + " or higher carbonized matter." );
          if( !player.removeItem( *catalyst, 1 ) )
            return;
          if( !player.removeItem( material, 1 ) )
          {
            player.addItem( *catalyst, 1 );
            return;
          }
          *socket = { static_cast< uint16_t >( type ), grade };
          player.writeItem( pGear );
          refresh( player );
          Common::Service< WorldServer >::ref().playerEvents().materiaMelded.publish( { player, pGear->getId(), material } );
          return;
        }
      }
      reply( player, "That item is not usable materia." );
    }
  }

  namespace
  {
    bool canWork( Entity::Player& player )
    {
      return player.isLoadingComplete() && player.isAlive() && !player.isInCombat() && !player.isOccupiedByEvent() &&
             !player.hasAction() && !player.hasCondition( Common::PlayerCondition::BoundByDuty ) &&
             !player.hasStatusEffectByFlag( Common::StatusEffectFlag::LockActions );
    }

    bool hasTool( Entity::Player& player )
    {
      auto pTool = player.getEquippedWeapon();
      return pTool && pTool->getDurability();
    }
  }

  uint32_t ixalRecipe( Common::ClassJob job, uint32_t product )
  {
    for( const auto& [ id, recipe ] : catalogue() )
      if( recipe.special && recipe.job == static_cast< int >( job ) && recipe.product == product )
        return id;
    return 0;
  }

  void startCraft( Entity::Player& player, uint32_t mode, uint32_t recipe, uint32_t count, uint64_t now )
  {
    if( !Common::isOfflineSession() || mode == 4 )
      return;

    // Command 700 uses 0/1 for manual/batch synthesis and 2/3 for the
    // corresponding special modes. Do not treat a special order as a normal recipe.
    if( mode > 1 || !recipe || recipe > UINT16_MAX || ( mode ? !count || count > 99 : count != 0 ) )
      return reply( player, "Invalid or unsupported synthesis request." );

    if( !now )
      now = Common::Util::getTimeMs();
    auto& state = activities[ player.getId() ];
    if( state.remaining || now < state.ready || !canWork( player ) || !hasTool( player ) )
      return reply( player, "You cannot synthesize right now." );
    auto it = catalogue().find( recipe );
    if( it != catalogue().end() && it->second.special )
    {
      const auto* pIxal = Ixal::recipe( it->second.product );
      if( !pIxal || !Ixal::canCraft( player, *pIxal ) )
        return reply( player, "You cannot synthesize this Ixali recipe right now." );
    }

    if( !mode )
      return craft( player, state, recipe, now, 1 );

    loadRecipes( player, state );
    if( it == catalogue().end() || !it->second.quick || !quickSynthesisUnlocked( player ) ||
        !state.completed.count( recipe ) || static_cast< int >( player.getClass() ) != it->second.job ||
        player.getLevel() < it->second.level )
      return reply( player, "Quick synthesis requires a level 10 crafter and a previously completed eligible recipe." );

    state.recipe = recipe;
    state.remaining = count;
    state.territory = player.getTerritoryId();
    state.origin = player.getPos();
    state.ready = now + 3000;
  }

  void cancelCraft( Entity::Player& player )
  {
    auto it = activities.find( player.getId() );
    if( it != activities.end() && it->second.remaining )
    {
      it->second.remaining = 0;
      it->second.ready = 0;
    }
  }

  void update( Entity::Player& player, uint64_t now )
  {
    auto it = activities.find( player.getId() );
    if( it == activities.end() || !it->second.remaining )
      return;

    auto& state = it->second;
    if( state.territory != player.getTerritoryId() || Common::Util::distance( state.origin, player.getPos() ) > 0.1f ||
        !canWork( player ) || !hasTool( player ) ||
        static_cast< int >( player.getClass() ) != catalogue().at( state.recipe ).job )
      return cancelCraft( player );

    if( now < state.ready )
      return;

    // Consume only one set of materials per tick. Recheck room and stock even
    // when the client sent a valid batch count before an inventory change.
    craft( player, state, state.recipe, now, 1 );
    if( state.ready <= now )
      return cancelCraft( player );
    if( !--state.remaining )
      reply( player, "Quick synthesis complete." );
  }

  void repairEquipment( Entity::Player& player, bool self, uint32_t storage, uint32_t slot, uint32_t item )
  {
    if( !Common::isOfflineSession() || storage != Common::GearSet0 || !player.isLoadingComplete() ||
        !player.isAlive() || player.isInCombat() || player.hasAction() )
      return;

    constexpr uint32_t menderEvent = 0xB0013;
    if( self ? player.isOccupiedByEvent() : !player.getEvent( menderEvent ) )
      return;
    if( slot != UINT32_MAX )
    {
      if( slot >= Common::SoulCrystal )
        return;
      auto pItem = player.getItemAt( Common::GearSet0, static_cast< uint16_t >( slot ) );
      if( !pItem || pItem->getId() + ( pItem->isHq() ? 1000000u : 0u ) != item )
        return;
    }
    repair( player, true, self, slot == UINT32_MAX ? static_cast< uint32_t >( Common::SoulCrystal ) : slot );
  }

  void openGatheringLog( Entity::Player& player )
  {
    if( !Common::isOfflineSession() ||
        ( player.getClass() != Common::ClassJob::Miner && player.getClass() != Common::ClassJob::Botanist ) )
      return;

    const auto now = Common::Util::getTimeMs();
    auto& state = activities[ player.getId() ];
    if( state.remaining || now < state.nextHint || now < state.ready || !canWork( player ) || !hasTool( player ) )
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
    if( command == "!cancelcraft" )
    {
      cancelCraft( player );
      return true;
    }
    if( command != "!gather" && command != "!ixal" && command != "!craft" && command != "!recipes" &&
        command != "!repair" && command != "!supply" && command != "!meld" && command != "!company" )
      return false;
    const auto now = Common::Util::getTimeMs();
    auto& state = activities[ player.getId() ];
    if( state.remaining || now < state.ready || !canWork( player ) )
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
      repair( player, mode == "all" || mode == "self", mode == "self" );
      return true;
    }
    uint32_t id = 0;
    input >> id;
    if( command == "!supply" || command == "!ixal" )
    {
      std::string extra;
      if( !input || !id || input >> extra )
        reply( player, command == "!supply" ? "Use !supply <item ID>." : "Use !ixal <component ID>." );
      else if( command == "!supply" )
        supply( player, state, id, now );
      else if( auto recipe = ixalRecipe( player.getClass(), id ) )
        startCraft( player, 0, recipe, 0, now );
      else
        reply( player, "No Ixal recipe for this component and class." );
    }
    else if( command == "!meld" )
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
    {
      uint32_t count;
      if( command == "!craft" && input >> count )
        startCraft( player, 1, id, count, now );
      else
        craft( player, state, command == "!recipes" ? 0 : id, now, command == "!recipes" ? id : 1 );
    }
    else
      reply( player, "Switch to a crafting class first." );
    return true;
  }

  void wear( Entity::Player& player )
  {
    if( !Common::isOfflineSession() || !player.isConnected() )
      return;
    bool changed = false;
    const auto wearAmount = World::FcBonuses::reduce( 300, World::FcBonuses::value( player, World::FcBonuses::GearWear ) );
    for( uint16_t slot = 0; slot < Common::SoulCrystal; ++slot )
    {
      auto pPiece = player.getItemAt( Common::GearSet0, slot );
      if( !pPiece || !pPiece->getDurability() )
        continue;
      pPiece->setDurability( pPiece->getDurability() > wearAmount ? pPiece->getDurability() - wearAmount : 0 );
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
