#include "Dungeon.h"
#include "InstanceContent.h"

#include <Actor/EventObject.h>
#include <Actor/Player.h>
#include <Encounter/Encounter.h>
#include <Exd/ExdData.h>
#include <Manager/LootTableMgr.h>
#include <Manager/ItemMgr.h>
#include <Manager/PlayerMgr.h>
#include <Manager/WarpMgr.h>
#include <Network/Util/PacketUtil.h>
#include <Random/RNGMgr.h>
#include <Service.h>
#include <Util/UtilMath.h>
#include <xiv_offline/OfflineParty.h>

#include <algorithm>
#include <fstream>
#include <nlohmann/json.hpp>

namespace Sapphire::World
{
  Dungeon::Dungeon( InstanceContent& instance ) : m_instance( instance )
  {
  }

  const std::optional< Common::Vector3 >& Dungeon::getCheckpoint() const
  {
    return m_checkpoint;
  }

  void Dungeon::load( const std::string& name )
  {
    const auto path = "dungeons/" + name + "/";
    std::ifstream input( "data/encounterTimelines/" + path + "route.json" );
    if( !input )
      throw std::runtime_error( "Missing dungeon route " + name );
    const auto route = nlohmann::json::parse( input );
    auto point = []( const auto& data ) -> Common::Vector3 {
      return { data.at( 0 ), data.at( 1 ), data.at( 2 ) };
    };
    auto object = [ & ]( const std::string& key ) {
      auto pObject = m_instance.getEObjByName( key );
      if( !pObject )
        throw std::invalid_argument( name + " missing object " + key );
      return pObject;
    };
    std::set< std::string > bindings;
    for( const auto& data : route.at( "steps" ) )
    {
      Step step;
      step.encounters = data.value( "encounters", std::vector< std::string >{} );
      if( data.contains( "encounter" ) )
        step.encounters.push_back( data.at( "encounter" ).get< std::string >() );
      step.objects = data.value( "objects", std::vector< std::string >{} );
      step.open = data.value( "open", std::vector< std::string >{} );
      if( step.objects.empty() == step.encounters.empty() )
        throw std::invalid_argument( name + " expected an encounter or objects" );
      for( const auto& key : step.encounters )
      {
        const auto definition = Encounter::EncounterDefinition::load( path + key );
        if( definition.key != key || m_instance.getEncounter( key ) )
          throw std::invalid_argument( name + " invalid encounter " + key );
        for( const auto& wave : definition.waves )
          if( !wave.device.empty() )
            object( wave.device );
        m_instance.registerEncounterDefinition( definition, m_instance.getAsInstanceContent() );
      }
      for( const auto& key : step.objects )
      {
        if( !bindings.insert( key ).second )
          throw std::invalid_argument( name + " duplicate object " + key );
        object( key )->setPermissionInvisibility( 1 );
      }
      for( const auto& key : step.open )
      {
        auto pGate = object( key );
        pGate->setPermissionInvisibility( 0 );
        pGate->setCollisionEnabled( true );
      }
      if( data.contains( "destination" ) )
        step.destination = point( data.at( "destination" ) );
      if( data.contains( "checkpoint" ) )
        step.checkpoint = point( data.at( "checkpoint" ) );
      if( data.contains( "sequence" ) )
        step.sequence = data.at( "sequence" ).get< uint8_t >();
      m_steps.push_back( std::move( step ) );
    }
    for( const auto& reward : route.at( "treasure" ) )
    {
      Treasure treasure{ reward.at( "encounter" ), reward.at( "table" ) };
      if( !m_instance.getEncounter( treasure.encounter ) ||
          !Common::Service< Manager::LootTableMgr >::ref().getLootTableByName( treasure.table ) )
        throw std::invalid_argument( name + " invalid treasure " + treasure.encounter );
      m_treasure.push_back( std::move( treasure ) );
    }
    if( !m_steps.empty() )
    {
      // Guildhests finish through the duty UI and have no exit or shortcut objects.
      if( auto pExit = m_instance.getEObjByName( "Exit" ) )
        pExit->setPermissionInvisibility( 1 );
      if( auto pShortcut = m_instance.getEObjByName( "Shortcut" ) )
        pShortcut->setPermissionInvisibility( 1 );
      beginStep();
    }
  }

  void Dungeon::beginStep()
  {
    m_used.clear();
    if( m_step == m_steps.size() )
    {
      if( auto pExit = m_instance.getEObjByName( "Exit" ) )
        pExit->setPermissionInvisibility( 0 );
      m_instance.setVar( 0, 255 );
      m_instance.setState( InstanceContentState::DutyFinished );
      return;
    }
    auto& step = m_steps[ m_step ];
    for( const auto& key : step.objects )
      m_instance.getEObjByName( key )->setPermissionInvisibility( 0 );
    for( const auto& key : step.encounters )
      m_instance.getEncounter( key )->init();
  }

  void Dungeon::finishStep()
  {
    auto& step = m_steps[ m_step ];
    for( const auto& key : step.open )
    {
      auto pObject = m_instance.getEObjByName( key );
      pObject->setCollisionEnabled( false );
      pObject->setPermissionInvisibility( 1 );
    }
    if( step.sequence )
      m_instance.setVar( 0, *step.sequence );
    if( step.checkpoint )
    {
      m_checkpoint = step.checkpoint;
      if( auto pShortcut = m_instance.getEObjByName( "Shortcut" ) )
        pShortcut->setPermissionInvisibility( 0 );
    }
    ++m_step;
    beginStep();
  }

  void Dungeon::update( uint64_t tickCount )
  {
    if( m_step < m_steps.size() && !m_steps[ m_step ].encounters.empty() )
    {
      bool complete = true;
      for( const auto& key : m_steps[ m_step ].encounters )
      {
        auto pEncounter = m_instance.getEncounter( key );
        pEncounter->update( tickCount );
        if( pEncounter->getStatus() != Encounter::EncounterStatus::SUCCESS )
          complete = false;
      }
      if( complete )
        finishStep();
    }
    awardTreasure();
  }

  void Dungeon::interact( Entity::Player& player, Entity::EventObject& object )
  {
    if( !m_instance.isPlayerBound( player.getId() ) || player.getTerritoryId() != m_instance.getGuId() ||
        !player.isAlive() || object.getPermissionInvisibility() || Common::Util::distance( player.getPos(), object.getPos() ) > 7.f )
      return;

    const auto name = object.getName();
    if( name == "Exit" && m_instance.getState() == InstanceContentState::DutyFinished )
    {
      Common::Service< Manager::PlayerMgr >::ref().onExitInstance( player );
      return;
    }
    if( m_instance.getState() != InstanceContentState::DutyInProgress || m_step == m_steps.size() )
      return;
    auto move = [ & ]( const Common::Vector3& target ) {
      Common::Service< Manager::WarpMgr >::ref().requestWarp( player, Common::WARP_TYPE_NORMAL_POS, target, player.getRot() );
    };
    if( name == "Shortcut" && m_checkpoint && !player.isInCombat() )
    {
      move( *m_checkpoint );
      return;
    }
    auto& step = m_steps[ m_step ];
    if( !step.encounters.empty() )
    {
      for( const auto& key : step.encounters )
        if( m_instance.getEncounter( key )->activateDevice( name ) )
          break;
      return;
    }
    if( std::find( step.objects.begin(), step.objects.end(), name ) == step.objects.end() || !m_used.insert( name ).second )
      return;
    object.setPermissionInvisibility( 1 );
    if( m_used.size() == step.objects.size() )
    {
      if( step.destination )
        move( *step.destination );
      finishStep();
    }
  }

  void Dungeon::awardTreasure()
  {
    for( auto& treasure : m_treasure )
    {
      if( treasure.awarded || m_instance.getEncounter( treasure.encounter )->getStatus() != Encounter::EncounterStatus::SUCCESS )
        continue;
      treasure.awarded = true;
      auto& loot = Common::Service< Manager::LootTableMgr >::ref();
      const auto results = loot.rollLoot( treasure.table );
      for( const auto& item : results.items )
        for( uint32_t i = 0; i < item.quantity; ++i )
          m_drops.push_back( { item.id } );
      if( !results.isEmpty() )
        for( const auto& [ id, pPlayer ] : m_instance.getPlayers() )
          if( pPlayer && pPlayer->isConnected() && !OfflineParty::isCompanion( id ) )
            Network::Util::Packet::sendChat( *pPlayer, Common::ChatType::SystemMessage, vote( *pPlayer, "list" ) );
    }
  }

  std::string Dungeon::vote( Entity::Player& player, const std::string& choice )
  {
    if( !m_instance.isPlayerBound( player.getId() ) || player.getTerritoryId() != m_instance.getGuId() || m_drops.empty() )
      return "No treasure awaiting a roll.";
    auto& drop = m_drops.front();
    const auto itemId = drop.item;
    auto& exd = Common::Service< Data::ExdData >::ref();
    auto pItem = exd.getRow< Excel::Item >( itemId );
    if( !pItem )
      return "Unknown treasure item.";
    const std::string item = pItem->getString( pItem->data().Text.SGL );
    if( choice != "need" && choice != "greed" && choice != "pass" )
      return "Treasure (" + std::to_string( m_drops.size() ) + ") - " + item + ". Use !loot need, !loot greed or !loot pass.";

    if( choice == "need" )
    {
      auto pJobs = exd.getRow< Excel::ClassJobCategory >( pItem->data().CondClassJob );
      const auto job = static_cast< size_t >( player.getClass() );
      if( !pJobs || job >= std::size( pJobs->data().ClassJob ) || !pJobs->data().ClassJob[ job ] )
        return "Your current job cannot roll Need on this item.";
    }
    if( choice != "pass" && pItem->data().OnlyOne )
    {
      Inventory::InventoryContainerPair location;
      const auto armory = static_cast< Common::InventoryType >( Manager::ItemMgr::getCharaEquipSlotCategoryToArmoryId( pItem->data().Slot ) );
      if( player.findFirstItemWithId( itemId, location, { Common::Bag0, Common::Bag1, Common::Bag2, Common::Bag3, Common::GearSet0, armory } ) )
        return "You already have this unique item. Use !loot pass.";
    }

    // Retrying a failed inventory write must not generate a different roll.
    if( !drop.playerRoll )
    {
      auto roll = Common::Service< Common::Random::RNGMgr >::ref().getRandGenerator< int >( 1, 99 );
      drop.playerRoll = roll.next();
      for( auto& pMember : OfflineParty::getLootCandidates( player, itemId ) )
      {
        const auto value = roll.next();
        if( value > drop.companionRoll )
        {
          drop.companionRoll = value;
          drop.winner = pMember;
        }
      }
    }
    const auto playerRoll = choice == "need" ? drop.playerRoll : 0;
    auto pWinner = drop.companionRoll > playerRoll ? drop.winner.lock() : nullptr;
    const auto best = pWinner ? drop.companionRoll : playerRoll;
    std::string result;
    if( pWinner )
    {
      if( !OfflineParty::grantLoot( player, pWinner->getId(), itemId ) )
        return "Could not save companion gear. The item is still pending.";
      result = pWinner->getName() + " won " + item;
    }
    else if( choice != "pass" )
    {
      if( !player.addItem( itemId ) )
        return "Cannot receive treasure. Free up inventory space and try again.";
      result = "You won " + item;
    }
    else
      result = "Passed on " + item;
    m_drops.pop_front();
    if( best )
      result += " (Need " + std::to_string( best ) + ")";
    else if( choice == "greed" )
      result += " (Greed " + std::to_string( drop.playerRoll ) + ")";
    if( !m_drops.empty() )
      result += ". " + vote( player, "list" );
    return result;
  }
}// namespace Sapphire::World
