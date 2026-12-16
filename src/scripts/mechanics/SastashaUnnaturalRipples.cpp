#include <ScriptObject.h>

#include <Actor/EventObject.h>
#include <Actor/BNpc.h>
#include <Encounter/Encounter.h>
#include <Encounter/TimelinePack.h>
#include <array>
#include <set>
#include <string>

using namespace Sapphire;
using namespace Sapphire::World::Encounter;

class SastashaUnnaturalRipples : public ScriptAPI::MechanicScript
{
public:
  void arm( const nlohmann::json& args, TimelinePack& pack, EncounterPtr pEncounter )
  {
    m_intervalMs = args.value( "intervalMs", uint64_t{ 500 } );
    m_nextUpdate = 0;
    m_wave = 0;
    m_releaseAt = 0;
    m_ambuscadeQueue.clear();
    m_armed = true;
  }

  void disarm( const nlohmann::json&, TimelinePack&, EncounterPtr )
  {
    m_armed = false;
    m_ambuscadeQueue.clear();
  }

  void update( uint64_t tick, TimelinePack& pack, EncounterPtr pEncounter ) override
  {
    if( !m_armed || !pEncounter || tick < m_nextUpdate )
      return;

    m_nextUpdate = tick + m_intervalMs;
    auto pDenn = pack.getBNpcByRef( "Denn The Orcatoothed", pEncounter );
    if( !pDenn || !pDenn->isAlive() || pDenn->getState() != Entity::BNpcState::Combat )
      return;

    for( auto id : m_ambuscadeQueue )
    {
      if( auto pGuard = pEncounter->getBNpc( id ); pGuard && pGuard->isAlive() )
        actionMgr().handleTargetedAction( *pGuard, 835, pGuard->getId(), 0 );
    }
    m_ambuscadeQueue.clear();

    // Each HP threshold adds new grates. Interrupting one keeps it closed for this sequence.
    static constexpr uint32_t thresholds[] = { 80, 60, 40 };
    if( m_wave < std::size( thresholds ) && pDenn->getHpPercent() <= thresholds[ m_wave ] )
    {
      if( pDenn->getCurrentAction() )
        return;
      if( auto pTarget = pDenn->hateListGetHighest(); pTarget && pTarget->isAlive() )
        actionMgr().handleTargetedAction( *pDenn, 834, pTarget->getId(), 0 );

      const auto first = m_wave == 0 ? 0 : m_wave + 1;
      for( size_t i = first; i < m_wave + 2; ++i )
        pack.requestPhaseTransition( Grates[ i ].name, "Bubbles" );

      if( !m_releaseAt )
        m_releaseAt = tick + 45000;
      if( ++m_wave == std::size( thresholds ) )
        m_releaseAt = std::min< uint64_t >( m_releaseAt, tick + 15000 );

      for( auto& pPlayer : pEncounter->getPlayersInside() )
        playerMgr().sendLogMessage( *pPlayer, 2040 );
    }

    if( !m_releaseAt || tick < m_releaseAt )
      return;

    m_releaseAt = 0;
    uint32_t count = 0;
    for( const auto& grate : Grates )
    {
      if( pack.isPhaseActive( grate.name, "Bubbles" ) )
      {
        pack.requestPhaseTransition( grate.name, "Guard Spawn" );
        ++count;
      }
    }

    if( count )
      for( auto& pPlayer : pEncounter->getPlayersInside() )
        playerMgr().sendLogMessage( *pPlayer, 2009, count );
  }

  void spawnGuardForEObj( const nlohmann::json& args, TimelinePack& pack, EncounterPtr pEncounter )
  {
    if( !m_armed || !pEncounter )
      return;

    auto pDenn = pack.getBNpcByRef( "Denn The Orcatoothed", pEncounter );
    if( !pDenn || !pDenn->isAlive() || pDenn->getState() != Entity::BNpcState::Combat )
      return;

    const auto name = args.at( "eobjName" ).get< std::string >();
    for( const auto& grate : Grates )
    {
      if( name != grate.name )
        continue;
      if( auto pExisting = pEncounter->getBNpc( grate.layout ); pExisting && pExisting->isAlive() )
        return;

      // Each dormant layout sits beside its corresponding grate.
      auto pGuard = pEncounter->spawnParticipant( grate.layout );
      if( !pGuard )
        return;

      m_ambuscadeQueue.insert( grate.layout );
      if( auto pTarget = pDenn->hateListGetHighest(); pTarget && pTarget->isAlive() )
        pGuard->aggro( pTarget );
      return;
    }
  }

private:
  struct Grate {
    const char* name;
    uint32_t layout;
  };

  static constexpr Grate Grates[] = {
          { "Unnaturalripples", 3978761 },
          { "Unnaturalripples_2", 4064937 },
          { "Unnaturalripples_1", 3978770 },
          { "Unnaturalripples_3", 4064938 } };

  bool m_armed{ false };
  uint64_t m_intervalMs{ 500 };
  uint64_t m_nextUpdate{ 0 };
  uint64_t m_releaseAt{ 0 };
  size_t m_wave{ 0 };
  std::set< uint32_t > m_ambuscadeQueue;
};

EXPOSE_MECHANIC_SCRIPT(
  SastashaUnnaturalRipples,
  MECHANIC_FUNCTION( arm ),
  MECHANIC_FUNCTION( disarm ),
  MECHANIC_FUNCTION( spawnGuardForEObj ),
);
