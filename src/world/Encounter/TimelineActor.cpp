#include "TimelineActor.h"

#include "TimelinePack.h"

#include "Phase.h"
#include "Trigger.h"
#include "TriggerCondition.h"

#include <Actor/BNpc.h>
#include <Action/Action.h>

#include "Encounter.h"

#include <Manager/PlayerMgr.h>
#include <Service.h>

#include <Territory/Territory.h>

namespace Sapphire::World::Encounter
{
  void TimelineActor::setTypeEObj( const std::string& eobjName )
  {
    m_type = TimelineActorType::EventObject;
    m_name = eobjName;
    m_layoutId = Common::INVALID_GAME_OBJECT_ID;
  }

  void TimelineActor::setTypeBNpc( const std::string& name, uint32_t layoutId )
  {
    m_type = TimelineActorType::BattleNpc;
    m_name = name;
    m_layoutId = layoutId;
  }

  TimelineActorType TimelineActor::getType() const
  {
    return m_type;
  }

  void TimelineActor::addPhase( PhasePtr pPhase )
  {
    if( m_phases.find( pPhase->getId() ) != m_phases.end() )
      throw std::runtime_error( "TimelineActor::addPhase duplicate Phase by ID " + std::to_string( pPhase->getId() ) );

    m_phases.emplace( pPhase->getId(), pPhase );
  }

  const std::string& TimelineActor::getName() const
  {
    return m_name;
  }

  uint32_t TimelineActor::getLayoutId() const
  {
    return m_layoutId;
  }

  bool TimelineActor::isPhaseActive( uint32_t phaseId ) const
  {
    if( m_pPhase )
      return m_pPhase->getId() == phaseId;
    return false;
  }

  bool TimelineActor::isPhaseActive( const std::string& phaseName ) const
  {
    if( m_pPhase )
      return m_pPhase->getName() == phaseName;
    return false;
  }

  PhasePtr TimelineActor::getPhaseById( uint32_t phaseId )
  {
    if( auto it = m_phases.find( phaseId ); it != m_phases.end() )
      return it->second;

    return nullptr;
  }

  PhasePtr TimelineActor::getPhaseByName( const std::string& phaseName )
  {
    for( const auto& [ id, pPhase ] : m_phases )
      if( pPhase->getName() == phaseName )
        return pPhase;

    return nullptr;
  }

  uint64_t TimelineActor::getPhaseElapsed() const
  {
    auto startTime = m_state.m_phaseState.m_startTime;
    if( startTime == 0 )
      startTime = Common::Util::getTimeMs();

    auto elapsed = Common::Util::getTimeMs() - startTime;

    return elapsed;
  }

  std::string_view TimelineActor::getPhaseName() const
  {
    if( m_pPhase )
      return m_pPhase->getName();

    return "";
  }

  void TimelineActor::update(  EncounterPtr pEncounter, TimelinePack& pack, uint64_t time )
  {
    if( m_phases.empty() || ( m_type == TimelineActorType::BattleNpc && !pEncounter->getBNpc( m_layoutId ) ) )
      return;

    if( !m_pPhase )
    {
      transitionPhase( pEncounter, pack, time, m_phases.at( m_initialPhaseId ) );
    }

    // update phase and schedules
    m_pPhase->update( *this, pack, m_state.m_phaseState, pEncounter, time );

    // fire any enabled triggers
    const auto& triggers = m_pPhase->getTriggers();
    for( const auto& [ id, trigger ] : triggers )
    {
      if( trigger.isEnabled( m_state.m_phaseState ) && trigger.isConditionMet( *this, pack, m_state.m_phaseState, pEncounter, time ) )
      {
        // trigger.execute may change the current phase, or fire a single timepoint
        trigger.execute( *this, pack, m_state.m_phaseState, pEncounter, time );
        break;
      }
    }
  }

  void TimelineActor::transitionPhase( EncounterPtr pEncounter, TimelinePack& pack, uint64_t time, PhasePtr pPhase )
  {
    // clean up if we already have a phase active
    if( m_pPhase )
      m_pPhase->onExit( *this, pack, m_state.m_phaseState, pEncounter, time );

    // set the new phase ptr
    m_pPhase = pPhase;

    // set the new phase id
    m_state.m_phaseId = pPhase->getId();

    // reset start time
    m_state.m_phaseState.m_startTime = 0;
    m_state.m_phaseState.m_scheduleInfo.clear();

    // reset triggers
    m_state.m_phaseState.m_triggerStates.clear();
    // enable/disable triggers according to default value in timeline
    for( const auto& [ id, trigger ] : pPhase->getTriggers() )
      m_state.m_phaseState.m_triggerStates.emplace( id, trigger.getDefaultEnabled() );

    // run setup for new phase
    m_pPhase->onEnter( *this, pack, m_state.m_phaseState, pEncounter, time );
  }

  void TimelineActor::addSubActor( const std::string& name )
  {
    m_subActors.emplace_back( name );
  }

  Entity::BNpcPtr TimelineActor::getBNpcByRef( const std::string& name, EncounterPtr pEncounter ) const
  {
    if( m_type != TimelineActorType::BattleNpc )
      return nullptr;
    auto pParent = pEncounter->getBNpc( m_layoutId );
    if( pParent && ( name == m_name || pParent->getSubActor( name ) ) )
      return pParent;
    return nullptr;
  }

  void TimelineActor::setTriggerEnabled( uint32_t phaseId, uint32_t triggerId, bool enabled )
  {
    // only fire if current phase is phaseId
    if( m_pPhase->getId() == phaseId )
    {
      auto& trigger = m_pPhase->getTriggers().at( triggerId );
      trigger.setEnabled( m_state.m_phaseState, enabled );
    }
  }

  void TimelineActor::shiftTimes( uint64_t durationMs )
  {
    m_state.shiftTimes( durationMs );
  }
};// namespace Sapphire::World::Encounter
