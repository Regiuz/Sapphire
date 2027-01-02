#include "Dungeon.h"
#include "InstanceContent.h"

#include <Actor/BNpc.h>
#include <Actor/Player.h>
#include <Actor/SubActor.h>
#include <Encounter/Encounter.h>
#include <Manager/ActionMgr.h>
#include <Network/CommonActorControl.h>
#include <Network/Util/PacketUtil.h>
#include <Random/RNGMgr.h>
#include <Service.h>

#include <algorithm>
#include <cmath>
#include <random>

namespace Sapphire::World
{
  void Dungeon::clearUltimaMark()
  {
    if( auto marked = m_ultima.marked.lock() )
      for( const auto& [ id, player ] : m_instance.getPlayers() )
        Network::Util::Packet::sendActorControl( *player, marked->getId(), 0x24 );
    m_ultima.marked.reset();
    m_ultima.markAt = 0;
  }

  // The damage samples in 2Xg4HTbW8p1qKJ3w/17 are impacts. Start the
  // telegraphs earlier and restart the primal sequence on each HP crossing.
  void Dungeon::updateUltimaRotation( uint64_t now, const Entity::BNpcPtr& boss )
  {
    auto fight = m_instance.getEncounter( "UltimaWeapon" );
    auto& s = m_ultima;
    using Stage = Ultima::Stage;
    auto& actions = Common::Service< Manager::ActionMgr >::ref();
    const auto center = fight->getArenaCenter();
    // Leave the boss at the center for the eleven-second Ultima cast.
    if( now >= fight->getStartTime() + 600000 )
    {
      if( !boss->hasFlag( Entity::Immobile ) )
      {
        boss->setFlag( Entity::Immobile );
        boss->setPos( center );
      }
      return;
    }
    auto tank = boss->hateListGetHighest();
    auto cast = [&]( unsigned action, const Entity::CharaPtr& target, unsigned potency ) {
      return target && !boss->getCurrentAction() &&
             actions.handleTargetedAction( *boss, action, target->getId(), 0, potency );
    };
    auto valid = [&]( const Entity::CharaPtr& player ) {
      return player && player->isPlayer() && player->isAlive() &&
             player->getTerritoryId() == m_instance.getGuId() && fight->isPositionInside( player->getPos() );
    };
    auto targets = [&] {
      std::vector< Entity::CharaPtr > players;
      for( const auto& actor : boss->getActionTargets( false ) )
        if( auto player = actor->getAsPlayer(); valid( player ) )
          players.push_back( player );
      auto rng = Common::Service< Common::Random::RNGMgr >::ref().getRNGEngine();
      std::shuffle( players.begin(), players.end(), *rng );
      if( players.size() > 2 )
        players.erase( std::remove( players.begin(), players.end(), tank ), players.end() );
      return players;
    };

    for( unsigned i = 0; i < s.hideAt.size(); ++i )
      if( s.hideAt[ i ] && now >= s.hideAt[ i ] )
      {
        if( auto actor = fight->getBNpc( 4391947 + i ) )
          actor->setFlag( Entity::Invisible );
        s.hideAt[ i ] = 0;
      }

    if( !s.stageAt )
    {
      s.stageAt = now;
      s.viscousAt = now + 16800;
      s.lasersAt = now + 27600;
    }
    const auto hp = ( boss->getHp() * 100ULL + boss->getMaxHp() - 1 ) / boss->getMaxHp();
    const auto stage = hp > 80 ? Stage::Garuda : hp > 65 ? Stage::Titan : hp > 50 ? Stage::Ifrit : Stage::Magitek;
    const auto previous = s.stage;
    if( stage > s.stage )
    {
      // The outgoing primal can still be casting when damage crosses
      // the threshold. Finish that cast before reusing its actor.
      const auto leaving = 4391949u - static_cast< unsigned >( previous );
      if( auto primal = fight->getBNpc( leaving ); primal && primal->getCurrentAction() )
        return;
      s.stage = stage;
      s.stageAt = now;
      s.step = 0;
      s.eruptions = {};
      s.purgeAt = now + ( stage == Stage::Titan ? 18200 : stage == Stage::Ifrit ? 16000 : 69000 );
      if( stage == Stage::Magitek )
      {
        s.rayAt = now + 7000;
        s.frontalAt = now + 13000;
        s.ventAt = now + 20700;
        s.bombAt = now + 26000;
        s.lasersAt = now + 15500;
      }
    }

    auto show = [&]( unsigned layout, const Common::Vector3& pos, float rot, unsigned duration ) {
      auto actor = fight->getBNpc( layout );
      if( !actor )
        actor = fight->spawnParticipant( layout, 0, 0, 0, &pos, rot, tank );
      if( actor )
      {
        actor->setPos( pos, false );
        actor->setRot( rot );
        actor->removeFlag( Entity::Invisible );
        actor->sendPositionUpdate( now );
        s.hideAt[ layout - 4391947 ] = now + duration;
      }
      return actor;
    };
    // At each extraction the departing primal briefly appears in front
    // of Ultima. Do not move an emitter until its existing cast resolves.
    if( s.stage > previous )
    {
      const auto layout = 4391949u - static_cast< unsigned >( previous );
      const auto facing = boss->getRot();
      const auto offset = Common::Vector3{ std::sin( facing ), 0.f, std::cos( facing ) } * 5.f;
      show( layout, boss->getPos() + offset, facing, 2300 );
    }
    auto ground = [&]( unsigned action, const Common::Vector3& pos, unsigned potency ) {
      for( unsigned i = 0; i < 12; ++i )
        if( auto slot = boss->getSubActor( "Ground" + std::to_string( i ) ); slot && !slot->pAction )
        {
          slot->pos = pos;
          slot->rot = 0.f;
          return actions.handleSubActorAction( *boss, *slot, action, 0, pos, potency );
        }
      return false;
    };
    auto radial = [&]( float angle, float radius ) {
      return center + Common::Vector3{ std::sin( angle ) * radius, 0.f, std::cos( angle ) * radius };
    };
    constexpr float pi = 3.14159265f;
    auto ring = [&]( bool outer, bool plume ) {
      const unsigned count = outer ? 8 : 4;
      const float radius = outer ? 16.f : plume ? 4.f : 6.4f;
      for( unsigned i = 0; i < count; ++i )
        ground( plume ? 1521 : 1522, radial( 2 * pi * i / count, radius ), plume ? 155 : 145 );
    };

    // The primal and Ultima can start overlapping casts. Snapshot the
    // direction once so players can move behind Garuda or sidestep Ifrit.
    const auto elapsed = now - s.stageAt;
    if( s.stage == Stage::Garuda )
    {
      constexpr unsigned cues[]{ 14000, 16400, 21100, 23500, 31000, 33400 };
      if( elapsed >= cues[ s.step ] )
      {
        if( s.step == 0 || s.step == 4 )
        {
          const auto delta = tank ? tank->getPos() - center : Common::Vector3{ 0.f, 0.f, 1.f };
          if( auto garuda = show( 4391949, center, std::atan2( delta.x, delta.z ), 4200 ) )
            actions.handleTargetedAction( *garuda, 1517, garuda->getId(), 0, 180 );
        }
        else if( s.step == 2 || s.step == 3 )
        {
          const bool eye = s.step == 2;
          if( auto primal = show( eye ? 4391949 : 4391948, center, 0.f, eye ? 3400 : 4900 ) )
            actions.handleTargetedAction( *primal, eye ? 1519 : 1520, primal->getId(), 0, eye ? 155 : 180 );
        }
        else
          cast( 1518, boss, 75 );
        if( ++s.step == std::size( cues ) )
        {
          s.step = 0;
          s.stageAt = now;
        }
      }
    }
    else if( s.stage == Stage::Titan )
    {
      constexpr unsigned cues[]{ 3000, 7000, 23000, 27000 };
      if( elapsed >= cues[ s.step ] )
      {
        ring( s.step == 0 || s.step == 3, s.step % 2 == 0 );
        if( ++s.step == std::size( cues ) )
        {
          s.step = 0;
          s.stageAt = now;
        }
      }
    }
    else if( s.stage == Stage::Ifrit )
    {
      // Move only after the line resolves. Moving its source during the
      // three-second wind-up would move the hitbox away from the omen.
      if( s.hideAt[ 0 ] && s.hideAt[ 0 ] <= now + 1100 )
        if( auto ifrit = fight->getBNpc( 4391947 ); ifrit && !ifrit->getCurrentAction() )
        {
          const auto end = radial( s.dashAngle, 18.f );
          const auto delta = end - ifrit->getPos();
          if( std::hypot( delta.x, delta.z ) > 30.f )
            ifrit->setPos( end );
        }
      constexpr unsigned cues[]{ 1000, 3000, 5000, 7000, 9000, 20500, 24000, 32000, 35500 };
      if( elapsed >= cues[ s.step ] )
      {
        if( !s.step )
        {
          auto players = targets();
          for( size_t i = 0; i < std::min( players.size(), s.eruptions.size() ); ++i )
            s.eruptions[ i ] = players[ i ];
        }
        if( s.step < 5 )
        {
          for( auto& weak : s.eruptions )
            if( auto victim = weak.lock(); valid( victim ) )
              ground( 1524, victim->getPos(), 160 );
        }
        else if( s.step == 5 || s.step == 7 )
        {
          auto rng = Common::Service< Common::Random::RNGMgr >::ref().getRNGEngine();
          s.dashAngle = std::uniform_int_distribution< int >( 0, 7 )( *rng ) * pi / 4;
          show( 4391947, radial( s.dashAngle, -18.f ), s.dashAngle, 7700 );
          for( int i = 0; i < 4; ++i )
            ground( 1521, radial( pi / 4 + i * pi / 2, 12.f ), 155 );
        }
        else
        {
          for( int i = -2; i <= 2; ++i )
            ground( 1521, radial( s.step == 6 ? 0.f : pi / 2, i * 8.f ), 155 );
          if( auto ifrit = show( 4391947, radial( s.dashAngle, -18.f ), s.dashAngle, 4100 ) )
            actions.handleTargetedAction( *ifrit, 1525, ifrit->getId(), 0, 210 );
        }
        if( ++s.step == std::size( cues ) )
        {
          s.step = 0;
          s.stageAt = now;
        }
      }
    }
    else
    {
      // The pursuing green orb is independent of the paired mines.
      // In the recorded pull the tracking orb hits after the second
      // airship sequence. Keep it separate from Boom's tether targets.
      if( s.wave >= 3 && now >= s.bombAt && !s.markAt )
      {
        const auto players = targets();
        if( !players.empty() && show( 4391950, boss->getPos(), 0.f, 9000 ) )
        {
          s.marked = players.front();
          s.markAt = s.lastMove = now;
          for( const auto& [ id, player ] : m_instance.getPlayers() )
            Network::Util::Packet::sendActorControl( *player, players.front()->getId(),
                                                     Network::ActorControl::CombatIndicationShow, 1 );
        }
        s.bombAt = now + 30800;
      }
      if( s.markAt )
      {
        auto orb = fight->getBNpc( 4391950 );
        auto target = s.marked.lock();
        if( !orb || !valid( target ) )
        {
          clearUltimaMark();
          if( orb )
            orb->setFlag( Entity::Invisible );
        }
        else if( now >= s.lastMove + 100 )
        {
          // A player can outrun the orb. Never speed it up to guarantee a hit.
          const auto delta = target->getPos() - orb->getPos();
          const float distance = std::hypot( delta.x, delta.z );
          const float travel = 0.003f * float( now - s.lastMove );
          orb->setPos( orb->getPos() + delta * std::min( 1.f, travel / std::max( 0.01f, distance ) ), false );
          orb->sendPositionUpdate( now );
          s.lastMove = now;
          if( now >= s.markAt + 8000 || ( now >= s.markAt + 2000 && distance <= travel + 1.f ) )
          {
            actions.handleTargetedAction( *orb, 1510, orb->getId(), 0, 175 );
            s.hideAt[ 3 ] = now + 800;
            clearUltimaMark();
          }
        }
      }
      // Reserve the boss for Boom, including a delayed cast after a busy tick.
      const bool incomingWave = s.phase == Ultima::Phase::Recovery;
      const auto wave = s.wave + ( incomingWave ? 1 : 0 );
      if( !s.done && ( incomingWave || ( s.phase == Ultima::Phase::Orbs && !s.started ) ) &&
          ( wave == 1 || hp <= ( wave == 2 ? 35 : 15 ) ) )
        return;
      // The final diamond interrupts the normal rotation. Do not unload
      // overdue rays and the frontal cleave on the group during the soak.
      if( s.wave == 3 && s.started && !s.done )
        return;
      if( now >= s.rayAt && !boss->getCurrentAction() )
      {
        // Three independent lanes snapshot different players at once.
        // Ultima stays facing the tank for its subsequent frontal attack.
        const auto players = targets();
        bool fired = false;
        for( unsigned i = 0; i < 3 && i < players.size(); ++i )
        {
          auto lane = boss->getSubActor( "Ground" + std::to_string( i ) );
          if( !lane || lane->pAction )
            continue;
          lane->pos = boss->getPos();
          const auto delta = players[ i ]->getPos() - lane->pos;
          lane->rot = std::atan2( delta.x, delta.z );
          fired |= actions.handleSubActorAction( *boss, *lane, 1507 + i, boss->getId(), lane->pos, 175 );
        }
        if( fired )
          s.rayAt = now + 30800;
      }
      if( now >= s.frontalAt && cast( 1506, tank, 175 ) )
        s.frontalAt = now + 30800;
      if( now >= s.ventAt && cast( 1504, boss, 100 ) )
        s.ventAt = now + 30800;
    }

    if( s.purgeAt && now >= s.purgeAt && cast( 1514, boss, 145 ) )
      s.purgeAt = now + ( s.stage == Stage::Magitek ? 82900 : 29000 );
    if( now >= s.viscousAt && cast( 1503, tank, 180 ) )
      s.viscousAt = now + ( s.wave >= 3 ? 15400 : 30000 );
    if( now >= s.lasersAt )
    {
      auto players = targets();
      if( !players.empty() && cast( 1505, players.front(), 150 ) )
        s.lasersAt = now + ( s.stage == Stage::Magitek ? 30800 : 83400 );
    }
  }
}
