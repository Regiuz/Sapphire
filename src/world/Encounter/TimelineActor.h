#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <map>
#include <unordered_map>

#include "ForwardsEncounter.h"
#include "Actor/BNpc.h"

#include "Phase.h"

#include "TimelineActorState.h"

#include <nlohmann/json.hpp>

namespace Sapphire::World::Encounter
{
  enum class TimelineActorType : uint32_t
  {
    EventObject,
    Director,
    BattleNpc
  };

  class TimelineActor
  {
  protected:
    std::map< uint32_t, PhasePtr > m_phases;
    std::vector< std::string > m_subActors;

    PhasePtr m_pPhase;

    TimelineActorState m_state;

  public:
    TimelineActorType m_type;
    uint32_t m_layoutId{ 0xE0000000 };
    uint32_t m_hp{ 0 };
    bool m_spawnTemplate{ false };
    std::string m_name;
    uint32_t m_initialPhaseId{ 1 };

    TimelineActor() : m_type( TimelineActorType::BattleNpc ) {}
    TimelineActor( const TimelineActor& rhs ) : m_type( rhs.m_type ),
                                                m_layoutId( rhs.m_layoutId ),
                                                m_hp( rhs.m_hp ),
                                                m_spawnTemplate( rhs.m_spawnTemplate ),
                                                m_name( rhs.m_name ),
                                                m_initialPhaseId( rhs.m_initialPhaseId )
    {
      m_subActors = rhs.m_subActors;
      m_phases = rhs.m_phases;
    }

    void setTypeEObj( const std::string& eobjName );

    void setTypeBNpc( const std::string& name, uint32_t layoutId );

    TimelineActorType getType() const;

    void addPhase( PhasePtr pPhase );

    const std::string& getName() const;

    uint32_t getLayoutId() const;

    bool isPhaseActive( uint32_t phaseId ) const;

    bool isPhaseActive( const std::string& phaseName ) const;

    PhasePtr getPhaseById( uint32_t phaseId );

    PhasePtr getPhaseByName( const std::string& phaseName );

    uint64_t getPhaseElapsed() const;

    std::string_view getPhaseName() const;

    // todo: make this sane
    void update( EncounterPtr pEncounter, TimelinePack& pack, uint64_t time );

    void transitionPhase( EncounterPtr pEncounter, TimelinePack& pack, uint64_t time, PhasePtr pPhase );

    const std::vector< std::string >& getSubActorNames() const { return m_subActors; }

    void setTriggerEnabled( uint32_t phaseId, uint32_t triggerId, bool enabled );

    Entity::BNpcPtr getBNpcByRef( const std::string& name, EncounterPtr pEncounter ) const;
    void addSubActor( const std::string& name );

    void shiftTimes( uint64_t durationMs );
  };
}// namespace Sapphire::World::Encounter
