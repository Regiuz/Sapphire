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
  namespace
  {
    // 3.3 Thornmarch Hard keeps the intro/Mogglesguard track while the guards
    // gather and only plays the King's theme once he is actually shown.
    constexpr uint16_t guardBgm = 178;
    constexpr uint16_t kingBgm = 179;
    constexpr uint32_t hiddenKing = Entity::Invisible | Entity::Untargetable;
    constexpr uint32_t holdKing = Entity::Immobile | Entity::AutoAttackDisabled;
    constexpr uint32_t holdGuard = holdKing | Entity::TurningDisabled | Entity::Untargetable;
  }

  struct HardTrial::Guard
  {
    Enemy healer, patient, tank;
    uint64_t arrival{}, releaseGuards{}, nextMark{}, nextShot{};
    uint32_t shots{}, meteors{}, nextThrust{};
    uint64_t secondPair{};
    std::vector< Player > meteorTargets;
    bool rain{}, revealed{}, released{};
    std::vector< Player > marks;
    std::vector< std::pair< Player, uint32_t > > provoked;
    uint64_t releaseAt{};
    void releaseTargets( HardTrial& owner )
    {
      for( const auto& [ player, previous ] : provoked )
      {
        if( tank && player->getTargetId() == tank->getId() )
          player->setTargetId( previous );
        owner.remove( player, 402 );
      }
      provoked.clear();
      tank.reset();
    }
    Action::ActionPtr cure, march;
  };

  void HardTrial::stageMoogle( const Enemy& npc, const Point& center )
  {
    const auto layout = npc->getLayoutId();
    if( layout == 4405798 )
      npc->setFlag( hiddenKing | holdKing );
    else if( layout >= 72001101 && layout <= 72001107 )
    {
      const auto angle = ( layout - 72001101u ) * ( 6.2831853f / 7.f );
      npc->setFlag( holdGuard );
      npc->setPos( center + Point{ 5.f * std::sin( angle ), 0, 5.f * std::cos( angle ) }, false );
      npc->setRot( std::atan2( -std::sin( angle ), -std::cos( angle ) ) );
    }
  }

  uint64_t HardTrial::guardActionStart() const
  {
    // FF Logs 3.3, guard segment end to King segment start, 24.86-26.79s.
    return start + 25000;
  }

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
    // The King opens with Memento. Nothing else may start before that cast,
    // even if the formation is already released.
    if( !count( 1628 ) ) return false;
    if( !guard->released ) return false;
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
    if( g.revealed && fight.getStatus() != EncounterStatus::SUCCESS )
      if( auto content = fight.m_pTeri->getAsInstanceContent(); content && content->getCurrentBGM() != guardBgm )
        content->setCurrentBGM( guardBgm );
    g.releaseTargets( *this );
  }

  void HardTrial::moogles()
  {
    if( !guard )
      guard = std::make_shared< Guard >();
    auto& g = *guard;
    const bool king = fight.m_definition.key == "KingMoggleMog";
    if( king && !g.arrival )
    {
      g.arrival = guardActionStart();
      g.releaseGuards = g.arrival + 8200;
      timers[ 1630 ] = g.arrival + 46600;
      timers[ 1619 ] = g.arrival + 21000;
      timers[ 1623 ] = g.arrival + 23000;
      timers[ 1616 ] = g.arrival + 30500;
      notice( "The Mogglesguard gather to summon their king!" );
    }
    if( king && g.arrival && !g.revealed && now >= g.arrival )
    {
      g.revealed = true;
      boss->removeFlag( hiddenKing );
      if( auto content = fight.m_pTeri->getAsInstanceContent(); content && content->getCurrentBGM() != kingBgm )
        content->setCurrentBGM( kingBgm );
    }
    if( king && !g.released && now >= g.releaseGuards && count( 1628 ) && !boss->getCurrentAction() )
    {
      boss->removeFlag( holdKing );
      g.released = true;
      for( uint32_t layout = 72001101; layout <= 72001107; ++layout )
        if( auto npc = fight.getBNpc( layout ) )
          npc->removeFlag( holdGuard );
    }
    if( king && !g.released )
      return;
    Enemy healer, bard, tank, archer, rogue, injured;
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
          case 721: archer = npc; break;
          case 723: bard = npc; break;
          case 724: rogue = npc; break;
        }
        if( npc->getHpPercent() < ( injured ? injured->getHpPercent() : 96u ) )
          injured = npc;
      }

    // Tailturner runs to a new victim between thrusts. Use normal
    // pursuit and melee range instead of hitting a remote random player.
    if( rogue && !party.empty() && g.nextThrust <= count( 1625 ) )
    {
      const auto& victim = party[ Common::Service< Common::Random::RNGMgr >::ref()
                                  .getRandGenerator< size_t >( 0, party.size() - 1 ).next() ];
      const auto lead = rogue->hateListGetHighestValue() - rogue->hateListGetValue( victim );
      rogue->hateListAdd( victim, static_cast< int32_t >( std::min( lead, static_cast< uint32_t >( INT32_MAX - 1 ) ) ) + 1 );
      g.nextThrust = count( 1625 ) + 1;
    }

    // Pom Meteor has two concurrent warnings, then another pair about
    // 3.1 seconds later (3.3 pulls 26 and 28). The regular action owns
    // the first warning. Each extra location has an independent emitter.
    if( king && boss->isAlive() )
    {
      if( count( 1631 ) > g.meteors && !g.secondPair )
      {
        const auto first = boss->getCurrentAction();
        if( first && first->getId() == 1631 )
        {
          // Both August pulls have four different targets. Keep the two
          // later players, but snapshot their positions at the next cast.
          g.meteorTargets = party;
          auto& targets = g.meteorTargets;
          auto primary = std::find_if( targets.begin(), targets.end(), [&]( const auto& player ){
            return player->getId() == first->getTargetId();
          } );
          if( primary == targets.end() )
            primary = std::min_element( targets.begin(), targets.end(), [&]( const auto& a, const auto& b ){
              return distance( first->getPos(), a->getPos() ) < distance( first->getPos(), b->getPos() );
            } );
          if( primary != targets.end() )
            targets.erase( primary );
          std::shuffle( targets.begin(), targets.end(), *Common::Service< Common::Random::RNGMgr >::ref().getRNGEngine() );
          if( !targets.empty() )
          {
            circle( 1631, targets.back()->getPos(), 180 );
            targets.pop_back();
          }
          g.secondPair = now + 3000;
        }
        g.meteors = count( 1631 );
      }
      if( g.secondPair && now >= g.secondPair )
      {
        size_t fired = 0;
        for( const auto& player : g.meteorTargets )
        {
          if( std::find( party.begin(), party.end(), player ) == party.end() )
            continue;
          if( circle( 1631, player->getPos(), 180 ) )
            ++fired;
          if( fired == 2 )
            break;
        }
        g.meteorTargets.clear();
        g.secondPair = 0;
        g.meteors = count( 1631 );
      }
    }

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
    // A reinforcement's first timer starts from its arrival. The healer
    // and bard should not spend overdue cooldowns on their first frame.
    if( !king && healer )
      timers.try_emplace( 1619, now + 10000 );
    if( !king && bard )
      timers.try_emplace( 1623, now + 3500 );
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
          for( const auto& npc : guards )
            if( distance( bard->getPos(), npc->getPos() ) <= 10.f )
              status( npc, 403, 8000 );
          record( 1623 );
        }
      }
    }
    if( !g.march && castDue( bard, 1623, 23000, 41500 ) )
      g.march = bard->getCurrentAction();

    if( !g.provoked.empty() && ( !g.tank->isAlive() || now >= g.releaseAt ) )
      g.releaseTargets( *this );

    // When Whiskerwall falls, the King inherits Come at Me Kupo (1630).
    // Both versions pull the closest three players' attention.
    auto caster = tank ? tank : king ? boss : nullptr;
    const auto provoke = tank ? 1616u : 1630u;
    if( caster && caster->isAlive() && !caster->getCurrentAction() && g.provoked.empty() && !party.empty() &&
        due( provoke, 30500, 26000 ) )
    {
      auto targets = party;
      std::stable_sort( targets.begin(), targets.end(), [&]( const auto& a, const auto& b ){
        return distance( caster->getPos(), a->getPos() ) < distance( caster->getPos(), b->getPos() );
      } );
      if( signal( caster, provoke, targets.front() ) )
      {
        g.tank = caster;
        g.releaseAt = now + 3000;
        for( size_t i = 0; i < std::min< size_t >( 3, targets.size() ); ++i )
        {
          const auto& target = targets[ i ];
          g.provoked.emplace_back( target, target->getTargetId() );
          status( target, 402, 3000, true );
        }
        record( provoke );
      }
      else
        timers[ provoke ] = now + 200;
    }
    for( const auto& entry : g.provoked )
      if( entry.first->isAlive() )
        entry.first->setTargetId( g.tank->getId() );
  }
}
