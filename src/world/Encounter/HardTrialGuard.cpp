#include "HardTrial.h"
#include "Action/Action.h"
#include "Actor/Player.h"
#include <algorithm>

namespace Sapphire::World::Encounter
{
  struct HardTrial::Guard
  {
    Enemy healer, patient, tank;
    Player provoked;
    uint64_t buffUntil{}, releaseAt{};
    uint32_t previousTarget{};
    Action::ActionPtr cure, march;
    std::vector< std::pair< Enemy, uint16_t > > boosted;
  };

  bool HardTrial::guardWaveDue( size_t wave ) const
  {
    // Whiskerwall opens alone. Reinforcements arrive at 20, 50 and 90s
    // unless the group has already cleared the preceding guards.
    static constexpr uint32_t at[] = { 20000, 50000, 90000 };
    return zone == 207 && fight.m_definition.key == "Mogglesguard" &&
           wave < 3 && now >= start + at[ wave ];
  }

  bool HardTrial::summonKing()
  {
    if( zone != 207 || fight.m_definition.key != "Mogglesguard" ||
        now < start + 150000 || fight.m_nextWave < fight.m_definition.waves.size() )
      return false;

    const bool partyAlive = std::any_of( party.begin(), party.end(),
      []( const Player& player ) { return player && player->isAlive(); } );
    if( !partyAlive )
      return false;

    unsigned survivors = 0;
    for( auto layout : { 4405787, 4405789, 4405791, 4405792, 4405794, 4405795, 4405797 } )
      if( auto npc = fight.getBNpc( layout ); npc && npc->isAlive() )
        ++survivors;

    fight.m_guardSurvivors = static_cast< uint8_t >( survivors );
    return true;
  }

  uint16_t HardTrial::mementoPotency( uint16_t base ) const
  {
    unsigned survivors = 0;
    for( auto layout : { 72001101, 72001102, 72001103, 72001104, 72001105, 72001106, 72001107 } )
      if( auto npc = fight.getBNpc( layout ); npc && npc->isAlive() )
        ++survivors;

    // The first Memento uses the revival snapshot taken when the king appears.
    if( count( 1628 ) == 0 && fight.m_pTeri )
      if( auto content = fight.m_pTeri->getAsInstanceContent(); content )
        if( auto encounter = content->getEncounter( "Mogglesguard" ); encounter )
          survivors = encounter->m_guardSurvivors;

    if( survivors >= 4 )
      return 9999;
    return static_cast< uint16_t >( base + base / 2 * survivors );
  }

  void HardTrial::clearGuards()
  {
    auto& g = *guard;
    if( g.provoked && g.provoked->getTargetId() == g.tank->getId() )
      g.provoked->setTargetId( g.previousTarget );
    for( auto& [ npc, original ] : g.boosted )
      npc->setCombatProfile( npc->getAutoAttackId(), npc->getCombatRange(), 3000, original );
  }

  void HardTrial::moogles()
  {
    if( !guard )
      guard = std::make_shared< Guard >();
    auto& g = *guard;
    Enemy healer, bard, tank, injured;
    std::vector< Enemy > guards;
    for( auto layout : { 4405787, 4405789, 4405791, 4405792, 4405794, 4405795, 4405797,
                         72001101, 72001102, 72001103, 72001104, 72001105, 72001106, 72001107 } )
      if( auto npc = fight.getBNpc( layout ); npc && npc->isAlive() )
      {
        guards.push_back( npc );
        switch( npc->getBNpcNameId() )
        {
          case 718: tank = npc; break;
          case 720: healer = npc; break;
          case 723: bard = npc; break;
        }
        if( npc->getHpPercent() < ( injured ? injured->getHpPercent() : 96u ) )
          injured = npc;
      }

    // Pom Cure resolves only when the original cast has finished undisturbed.
    if( g.cure )
    {
      if( !g.healer || !g.healer->isAlive() || g.cure->isInterrupted() ||
          g.healer->getCurrentAction() != g.cure )
      {
        const bool finished = g.healer && g.healer->isAlive() && !g.cure->isInterrupted() &&
                              g.cure->getCastTimeRest() == 0;
        bool healed = false;
        if( finished && g.patient && g.patient->isAlive() )
        {
          const auto before = g.patient->getHp();
          g.patient->heal( g.patient->getMaxHp() / 5 );
          healed = g.patient->getHp() > before;
          if( healed )
            record( 1619 );
        }
        g.cure.reset();
        g.healer.reset();
        g.patient.reset();
        if( !healed )
          timers[ 1619 ] = now + 400;
      }
    }
    if( injured && !g.cure && castDue( healer, 1619, 21000, 16600 ) )
    {
      g.healer = healer;
      g.patient = injured;
      g.cure = healer->getCurrentAction();
    }
    if( g.buffUntil && now >= g.buffUntil )
    {
      for( auto& [ npc, original ] : g.boosted )
        npc->setCombatProfile( npc->getAutoAttackId(), npc->getCombatRange(), 3000, original );
      g.boosted.clear();
      g.buffUntil = 0;
    }
    // March buffs once, and only when the original cast has finished undisturbed.
    if( g.march )
    {
      if( !bard || !bard->isAlive() || g.march->isInterrupted() ||
          bard->getCurrentAction() != g.march )
      {
        const bool finished = bard && bard->isAlive() && !g.march->isInterrupted() &&
                              g.march->getCastTimeRest() == 0;
        g.march.reset();
        if( !finished )
          timers[ 1623 ] = now + 2000;
        else
        {
          for( auto& [ npc, original ] : g.boosted )
            npc->setCombatProfile( npc->getAutoAttackId(), npc->getCombatRange(), 3000, original );
          g.boosted.clear();
          for( auto& npc : guards )
          {
            const auto potency = npc->getAutoAttackPotency();
            g.boosted.emplace_back( npc, potency );
            npc->setCombatProfile( npc->getAutoAttackId(), npc->getCombatRange(), 3000, potency * 6 / 5 );
            status( npc, 403, 8000 );
          }
          record( 1623 );
          g.buffUntil = now + 8000;
        }
      }
    }
    if( !g.march && castDue( bard, 1623, 23000, 41500 ) )
      g.march = bard->getCurrentAction();

    if( g.provoked && ( !tank || !g.provoked->isAlive() || now >= g.releaseAt ) )
    {
      if( g.provoked->getTargetId() == g.tank->getId() )
        g.provoked->setTargetId( g.previousTarget );
      remove( g.provoked, 402 );
      g.provoked.reset();
    }
    if( castDue( tank, 1616, 30500, 26000 ) )
    {
      g.tank = tank;
      g.provoked = party[ count( 1616 ) % party.size() ];
      g.previousTarget = g.provoked->getTargetId();
      g.releaseAt = now + 3000;
      status( g.provoked, 402, 3000 );
      record( 1616 );
    }
    if( g.provoked )
      g.provoked->setTargetId( g.tank->getId() );
  }
}
