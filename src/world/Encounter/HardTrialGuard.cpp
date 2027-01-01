#include "HardTrial.h"
#include "Action/Action.h"
#include "Actor/Player.h"
#include "Manager/ActionMgr.h"
#include "Network/CommonActorControl.h"
#include "Network/Util/PacketUtil.h"
#include "Territory/InstanceContent.h"
#include <Random/RNGMgr.h>
#include <algorithm>
#include <cmath>

namespace Sapphire::World::Encounter
{
  struct HardTrial::Guard
  {
    Enemy healer, patient, tank;
    uint64_t arrival{}, releaseGuards{}, nextMark{}, nextShot{};
    uint32_t kingFlags{}, shots{};
    bool rain{};
    std::map< uint32_t, uint32_t > formation;
    std::vector< Player > marks;
    Player provoked;
    uint64_t buffUntil{}, releaseAt{};
    uint32_t previousTarget{};
    Action::ActionPtr cure, march;
    std::vector< std::pair< Enemy, uint16_t > > boosted;
  };

  bool HardTrial::guardWaveDue( size_t wave ) const
  {
    // Whiskerwall opens alone. Reinforcements arrive at 20, 50 and 90s
    // even if the group cleared the previous guards ahead of schedule.
    static constexpr uint32_t at[] = { 20000, 50000, 90000 };
    return zone == 207 && fight.m_definition.key == "Mogglesguard" &&
           wave < 3 && now >= start + at[ wave ];
  }

  bool HardTrial::awaitingGuards() const
  {
    return zone == 207 && fight.m_definition.key == "Mogglesguard" &&
           fight.m_nextWave < fight.m_definition.waves.size() &&
           !party.empty() && !guardWaveDue( fight.m_nextWave );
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

  void HardTrial::guardMarker( const Player& target, bool show ) const
  {
    for( const auto& [ id, viewer ] : fight.m_pTeri->getPlayers() )
      Network::Util::Packet::sendActorControl( *viewer, target->getId(),
        show ? Network::ActorControl::CombatIndicationShow : 0x24, show ? 38 : 0 );
  }

  bool HardTrial::guardAllows( uint32_t action ) const
  {
    if( fight.m_definition.key != "KingMoggleMog" ) return true;
    if( !guard || !guard->arrival || now < guard->arrival ) return false;
    // 3.3 pulls 24/26/28/76 start the second Memento at 65% HP,
    // 65-82 seconds apart. A slow burn must not trigger it on a timer.
    if( action == 1628 )
      return !count( 1628 ) || ( count( 1628 ) == 1 && now >= guard->releaseGuards &&
        uint64_t( boss->getHp() ) * 100 <= uint64_t( boss->getMaxHp() ) * 65 );
    if( now < guard->releaseGuards ) return false;
    // The King learns the corresponding attack only when that guard falls.
    const auto layout = action == 1631 ? 72001105u : action == 1632 ? 72001103u : action == 1629 ? 72001102u : 0u;
    if( !layout ) return true;
    const auto source = fight.getBNpc( layout );
    return !source || !source->isAlive();
  }

  void HardTrial::clearGuards()
  {
    auto& g = *guard;
    for( const auto& target : g.marks ) guardMarker( target, false );
    if( g.kingFlags ) boss->removeFlag( g.kingFlags );
    for( const auto& [ layout, flags ] : g.formation )
      if( auto npc = fight.getBNpc( layout ) ) npc->removeFlag( flags );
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
    const bool king = fight.m_definition.key == "KingMoggleMog";
    if( king && !g.arrival )
    {
      // The revived guards gather before the King appears, then stay in
      // formation until after the opening Memento (reference 11:57-12:32).
      g.arrival = now + 18500;
      g.releaseGuards = g.arrival + 8200;
      g.kingFlags = ( Entity::Immobile | Entity::Invisible | Entity::Untargetable |
                      Entity::AutoAttackDisabled ) & ~boss->getFlags();
      boss->setFlag( g.kingFlags );
      timers[ 1619 ] = g.arrival + 21000;
      timers[ 1623 ] = g.arrival + 23000;
      timers[ 1616 ] = g.arrival + 30500;
      notice( "The Mogglesguard gather to summon their king!" );
    }
    if( king && g.kingFlags && now >= g.arrival )
    {
      boss->removeFlag( g.kingFlags );
      g.kingFlags = 0;
    }
    Enemy healer, bard, tank, archer, injured;
    std::vector< Enemy > guards;
    for( auto layout : { 4405787, 4405789, 4405791, 4405792, 4405794, 4405795, 4405797,
                         72001101, 72001102, 72001103, 72001104, 72001105, 72001106, 72001107 } )
      if( auto npc = fight.getBNpc( layout ); npc && npc->isAlive() )
      {
        if( king && now < g.releaseGuards )
        {
          if( !g.formation.count( layout ) )
          {
            const auto angle = ( layout - 72001101u ) * ( 6.2831853f / 7.f );
            const auto flags = ( Entity::Immobile | Entity::TurningDisabled | Entity::AutoAttackDisabled |
                                 Entity::Untargetable ) & ~npc->getFlags();
            g.formation[ layout ] = flags;
            npc->setFlag( flags );
            travel( npc, fight.getArenaCenter() + Point{ 5.f * std::sin( angle ), 0, 5.f * std::cos( angle ) },
                    std::atan2( -std::sin( angle ), -std::cos( angle ) ), now );
          }
          continue;
        }
        if( auto it = g.formation.find( layout ); it != g.formation.end() )
        {
          npc->removeFlag( it->second );
          g.formation.erase( it );
        }
        guards.push_back( npc );
        switch( npc->getBNpcNameId() )
        {
          case 718: tank = npc; break;
          case 720: healer = npc; break;
          case 721: archer = npc; break;
          case 723: bard = npc; break;
        }
        if( npc->getHpPercent() < ( injured ? injured->getHpPercent() : 96u ) )
          injured = npc;
      }

    if( king && now < g.releaseGuards ) return;

    // 3.3 pulls 24/26/28 show a warning, four shots on one player,
    // then a separate four-target rain after the third volley.
    const auto clearMarks = [&] {
      for( const auto& target : g.marks ) guardMarker( target, false );
      g.marks.clear();
      g.shots = 0;
    };
    if( !archer )
      clearMarks();
    else
    {
      if( !g.nextMark ) g.nextMark = king ? g.arrival + 22600 : now + 6000;
      if( !g.shots && now >= g.nextMark && !archer->getCurrentAction() )
      {
        g.rain = king && count( 1635 ) % 3 == 0 && count( 1635 ) > count( 1636 ) * 3;
        const auto warning = g.rain ? 1636u : 1635u;
        auto candidates = party;
        std::shuffle( candidates.begin(), candidates.end(), *Common::Service< Common::Random::RNGMgr >::ref().getRNGEngine() );
        for( const auto& target : candidates )
        {
          if( !signal( archer, warning, target ) ) break;
          guardMarker( target, true );
          g.marks.push_back( target );
          if( g.marks.size() == ( g.rain ? 4u : 1u ) ) break;
        }
        if( !g.marks.empty() )
        {
          record( warning );
          g.shots = g.rain ? 1 : 4;
          g.nextShot = now + 4900;
          g.nextMark = now + ( g.rain || ( king && count( 1635 ) % 3 == 0 ) ? 14000 : 17600 );
        }
      }
      if( g.shots && now >= g.nextShot )
      {
        const auto action = g.rain ? 1622u : 1621u;
        bool fired = false;
        for( const auto& target : g.marks )
        {
          if( std::find( party.begin(), party.end(), target ) == party.end() ) continue;
          if( Common::Service< Manager::ActionMgr >::ref().handleTargetedAction( *archer, action, target->getId(), 0, 90 ) )
          {
            record( action );
            fired = true;
          }
        }
        if( !fired || g.shots == 1 ) clearMarks();
        else
        {
          --g.shots;
          g.nextShot = now + 1100;
        }
      }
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
    if( injured && !g.cure && healer && !healer->getCurrentAction() &&
        due( 1619, 21000, 16600 ) )
    {
      if( signal( healer, 1619, injured ) )
      {
        g.healer = healer;
        g.patient = injured;
        g.cure = healer->getCurrentAction();
      }
      else
        timers[ 1619 ] = now + 200;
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
            if( distance( bard->getPos(), npc->getPos() ) > 10.f ) continue;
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
    if( tank && !tank->getCurrentAction() && !party.empty() )
    {
      const auto selected = party[ count( 1616 ) % party.size() ];
      if( selected && due( 1616, 30500, 26000 ) )
      {
        if( signal( tank, 1616, selected ) )
        {
          g.tank = tank;
          g.provoked = selected;
          g.previousTarget = g.provoked->getTargetId();
          g.releaseAt = now + 3000;
          status( g.provoked, 402, 3000 );
          record( 1616 );
        }
        else
          timers[ 1616 ] = now + 200;
      }
    }
    if( g.provoked )
      g.provoked->setTargetId( g.tank->getId() );
  }
}
