#include "Dungeon.h"
#include "InstanceContent.h"
#include "InstanceObjectCache.h"

#include <DatCategories/InstanceObjectParser.h>

#include <Actor/EventObject.h>
#include <Actor/Player.h>
#include <Encounter/Encounter.h>
#include <Exd/ExdData.h>
#include <Manager/LootTableMgr.h>
#include <Manager/PlayerMgr.h>
#include <Manager/WarpMgr.h>
#include <Service.h>
#include <Util/UtilMath.h>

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
    m_visibleObjectives = route.value( "visibleObjectives", false );
    m_scriptedDirector = route.value( "scriptedDirector", false );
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
      step.optional = data.value( "optional", std::vector< std::string >{} );
      step.skipIf = data.value( "skipIf", std::string{} );
      if( step.objects.empty() == step.encounters.empty() )
        throw std::invalid_argument( name + " expected an encounter or objects" );
      auto encounters = step.encounters;
      encounters.insert( encounters.end(), step.optional.begin(), step.optional.end() );
      for( const auto& key : encounters )
      {
        const auto definition = Encounter::EncounterDefinition::load( path + key );
        if( definition.key != key || m_instance.getEncounter( key ) )
          throw std::invalid_argument( name + " invalid encounter " + key );
        for( const auto& wave : definition.waves )
        {
          if( !wave.device.empty() )
            object( wave.device );
          for( const auto& name : wave.switches )
            object( name )->setHidden( false );
        }
        m_instance.registerEncounterDefinition( definition, m_instance.getAsInstanceContent() );
      }
      for( const auto& key : step.objects )
      {
        if( !bindings.insert( key ).second )
          throw std::invalid_argument( name + " duplicate object " + key );
        object( key )->setHidden( !m_visibleObjectives );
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
    // The 3.3 client reserves forty independent treasure object slots.
    if( route.at( "treasure" ).size() > 40 )
      throw std::invalid_argument( name + " exceeds the treasure object limit" );
    std::set< uint32_t > layouts;
    for( const auto& reward : route.at( "treasure" ) )
    {
      Treasure treasure{};
      const bool onEntry = reward.value( "availableOnEntry", false );
      if( onEntry == reward.contains( "encounter" ) )
        throw std::invalid_argument( name + " requires exactly one treasure unlock condition" );
      treasure.encounter = reward.value( "encounter", std::string{} );
      treasure.objective = reward.value( "objective", std::string{} );
      if( reward.contains( "directItem" ) == reward.contains( "table" ) )
        throw std::invalid_argument( name + " requires either a direct item or a loot table" );
      if( reward.contains( "directItem" ) )
      {
        treasure.directItem = reward.at( "directItem" );
        if( !treasure.directItem || !Common::Service< Data::ExdData >::ref().getRow< Excel::Item >( treasure.directItem ) )
          throw std::invalid_argument( name + " invalid direct treasure item" );
      }
      else
      {
        treasure.table = reward.at( "table" );
        if( !Common::Service< Manager::LootTableMgr >::ref().getLootTableByName( treasure.table ) )
          throw std::invalid_argument( name + " invalid loot table " + treasure.table );
      }
      treasure.layoutId = reward.at( "layoutId" );
      auto& cache = Common::Service< InstanceObjectCache >::ref();
      auto pLayout = cache.getTreasure( m_instance.getTerritoryTypeId(), treasure.layoutId );
      if( !pLayout || !pLayout->header.BaseId || !layouts.insert( treasure.layoutId ).second ||
          ( !onEntry && ( treasure.encounter.empty() || !m_instance.getEncounter( treasure.encounter ) ) ) )
        throw std::invalid_argument( name + " invalid treasure " + treasure.encounter );

      const auto& transform = pLayout->header.Transformation;
      const auto& pos = transform.Translation;
      const auto& rot = transform.Rotation;
      treasure.baseId = pLayout->header.BaseId;
      treasure.position = { pos.x, pos.y, pos.z };
      treasure.rotation = Common::Util::eulerToDirection( { rot.x, rot.y, rot.z } );
      m_treasure.push_back( std::move( treasure ) );
    }
    if( !m_steps.empty() )
    {
      // Guildhests finish through the duty UI and have no exit or shortcut objects.
      if( auto pExit = m_instance.getEObjByName( "Exit" ) )
        pExit->setHidden( true );
      if( auto pShortcut = m_instance.getEObjByName( "Shortcut" ) )
        pShortcut->setHidden( true );
      initObjectives();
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
      if( !m_scriptedDirector )
        m_instance.setVar( 0, 255 );
      m_instance.setState( InstanceContentState::DutyFinished );
      return;
    }
    auto& step = m_steps[ m_step ];
    if( !step.skipIf.empty() && m_completed.count( step.skipIf ) )
    {
      finishStep();
      return;
    }
    for( const auto& key : step.optional )
    {
      m_optional.insert( key );
      m_instance.getEncounter( key )->init();
    }
    if( !m_visibleObjectives )
      for( const auto& key : step.objects )
        m_instance.getEObjByName( key )->setPermissionInvisibility( 0 );
    for( const auto& key : step.encounters )
      m_instance.getEncounter( key )->init();
  }

  void Dungeon::finishStep()
  {
    auto& step = m_steps[ m_step ];
    m_partyDestination.reset();
    for( const auto& key : step.open )
      openGate( key );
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
    updateLoot( tickCount );
    for( auto it = m_optional.begin(); it != m_optional.end(); )
    {
      auto fight = m_instance.getEncounter( *it );
      updateObjectives( *it, tickCount );
      fight->update( tickCount );
      if( fight->getStatus() == Encounter::EncounterStatus::SUCCESS )
        it = m_optional.erase( it );
      else
        ++it;
    }
    if( m_step < m_steps.size() && !m_steps[ m_step ].encounters.empty() )
    {
      bool complete = true;
      for( const auto& key : m_steps[ m_step ].encounters )
      {
        auto pEncounter = m_instance.getEncounter( key );
        updateObjectives( key, tickCount );
        pEncounter->update( tickCount );
        if( pEncounter->getStatus() != Encounter::EncounterStatus::SUCCESS )
          complete = false;
      }
      if( complete )
        finishStep();
    }
    if( m_doomDeadline )
      updateDoom( tickCount );
    unlockTreasure();
  }

  bool Dungeon::isCurrentObjective( const std::string& name ) const
  {
    if( m_step >= m_steps.size() || m_used.count( name ) )
      return false;
    const auto& objects = m_steps[ m_step ].objects;
    return std::find( objects.begin(), objects.end(), name ) != objects.end();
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
    if( interactObjective( player, object ) )
      return;
    if( !step.encounters.empty() )
    {
      for( const auto& key : step.encounters )
        if( m_instance.getEncounter( key )->activateDevice( name ) )
          break;
      return;
    }
    if( !isCurrentObjective( name ) )
      return;
    m_used.insert( name );
    object.setHidden( true );
    if( m_used.size() == step.objects.size() )
    {
      if( step.destination )
        move( *step.destination );
      finishStep();
    }
  }
}// namespace Sapphire::World
