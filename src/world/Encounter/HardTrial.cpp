#include "HardTrial.h"
#include "Actor/Player.h"
#include "Manager/ActionMgr.h"
#include "Manager/PlayerMgr.h"
#include "Network/CommonActorControl.h"
#include "Network/PacketWrappers/WarpPacket.h"
#include "WorldServer.h"
#include "Territory/InstanceContent.h"
#include "Manager/StatusEffectMgr.h"
#include "Action/Action.h"
#include "AI/EnemySkills.h"
#include "Network/Util/PacketUtil.h"
#include "StatusEffect/StatusEffect.h"
#include "xiv_offline/OfflineParty.h"
#include <Random/RNGMgr.h>
#include <algorithm>
#include <cmath>

namespace Sapphire::World::Encounter
{
  namespace
  {
    struct Trial
    {
      uint32_t zone, layout;
      const char* key;
    };
    constexpr Trial trials[] = {
      { 292, 3292760, "Ifrit" }, { 293, 4145873, "Titan" }, { 294, 4261623, "Garuda" },
      { 207, 4405787, "Mogglesguard" }, { 207, 4405798, "KingMoggleMog" },
      { 281, 4600253, "Leviathan" }, { 374, 4712010, "Ramuh" }, { 377, 72002401, "Shiva" },
      { 432, 72003101, "Ravana" }, { 436, 72003304, "Bismarck" }
    };
  }

  bool HardTrial::supports( uint32_t territory, const std::string& key )
  {
    for( const auto& trial : trials )
      if( territory == trial.zone && key == trial.key )
        return true;
    return false;
  }

  HardTrial::HardTrial( Encounter& encounter, uint32_t territory, uint64_t time ) :
    fight( encounter ), zone( territory ), start( time )
  {
    for( const auto& trial : trials )
      if( trial.zone == zone && fight.m_definition.key == trial.key )
        boss = fight.getBNpc( trial.layout );
  }

  void HardTrial::update( uint64_t time )
  {
    now = time;
    hints.clear();
    party.clear();
    if( !boss || ( !boss->isAlive() && zone != 207 ) )
      return;
    std::set< Entity::GameObjectPtr > players;
    for( const auto& [ id, owner ] : fight.m_pTeri->getPlayers() )
    {
      players.insert( owner );
      OfflineParty::addActionTargets( *owner, players, false, false );
    }
    for( const auto& actor : players )
      if( auto player = actor->getAsPlayer(); player && player->isAlive() &&
          player->getTerritoryId() == boss->getTerritoryId() && fight.isPositionInside( player->getPos() ) )
        party.push_back( player );
    if( party.empty() )
      return;
    std::sort( party.begin(), party.end(), []( const auto& a, const auto& b ){ return a->getId() < b->getId(); } );
    updateMotion();
    updateTransition();
    switch( zone )
    {
      case 292: ifrit(); break;
      case 293: titan(); break;
      case 294: garuda(); break;
      case 207: moogles(); break;
      case 281: leviathan(); break;
      case 374: ramuh(); break;
      case 377: shiva(); break;
      case 432: ravana(); break;
      case 436:
        if( fight.m_nextWave == 1 && !fight.m_completedWaves )
          timers.try_emplace( 4933, now + 5500 );
        break;
    }
  }

  void HardTrial::clear()
  {
    if( zone == 293 && boss && !boss->isAlive() )
      battleTalk( 3805 );
    endMotion();
    for( const auto& clone : fire.doubles )
      vanish( clone.actor );
    fire = {};
    if( deck )
      clearDeck();
    if( ice )
      clearIce();
    if( lightning )
      clearRamuh();
    if( wind )
      clearGaruda();
    if( guard )
      clearGuards();
    for( const auto& entry : applied )
      if( auto target = entry.target.lock() )
        target->removeSingleStatusEffectById( entry.status, entry.source );
    if( boss && transition && transition->getId() == 2466 )
      boss->setInvincibilityType( Common::InvincibilityNone );
    if( boss )
      boss->cancelSubActors();
    applied.clear();
    hints.clear();
    party.clear();
  }

  bool HardTrial::due( uint32_t key, uint32_t firstMs, uint32_t periodMs )
  {
    auto& next = timers.try_emplace( key, start + firstMs ).first->second;
    if( now < next )
      return false;
    next = periodMs ? now + periodMs : UINT64_MAX;
    return true;
  }

  bool HardTrial::castDue( const Enemy& source, uint32_t action, uint32_t firstMs, uint32_t periodMs )
  {
    if( !source || source->getCurrentAction() || !due( action, firstMs, periodMs ) )
      return false;
    if( signal( source, action, source ) )
      return true;
    // A temporary action lock should not consume an entire rotation.
    timers[ action ] = now + 200;
    return false;
  }

  bool HardTrial::resolved( uint32_t action, uint32_t firstMs, uint32_t periodMs )
  {
    auto it = pending.find( action );
    if( it == pending.end() )
    {
      if( !castDue( boss, action, firstMs, periodMs ) )
        return false;
      if( auto cast = boss->getCurrentAction() )
      {
        pending.emplace( action, cast );
        return false;
      }
      return true; // instant action
    }

    auto cast = it->second;
    if( !cast->isInterrupted() && boss->getCurrentAction() == cast )
      return false;
    pending.erase( it );
    if( !cast->isInterrupted() && cast->getCastTimeRest() == 0 )
      return true;
    timers[ action ] = now + 2000;
    return false;
  }

  void HardTrial::record( uint32_t action )
  {
    ++counts[ action ];
  }

  unsigned HardTrial::count( uint32_t action ) const
  {
    auto it = counts.find( action );
    return it == counts.end() ? 0u : it->second;
  }

  void HardTrial::playTimeline( uint32_t id ) const
  {
    Network::Util::Packet::sendActorControl( boss->getInRangePlayerIds(), boss->getId(),
                                            Network::ActorControl::PlayCharacterActionTimeline, id );
  }

  void HardTrial::battleTalk( uint32_t row ) const
  {
    if( auto instance = fight.m_pTeri->getAsInstanceContent() )
      for( const auto& [ id, player ] : instance->getPlayers() )
        Manager::PlayerMgr::sendBattleTalk( *player, row, instance->getDirectorId(), 2,
                                            boss->getBNpcNameId(), boss->getId(), 4000 );
  }

  void HardTrial::announce( uint32_t row ) const
  {
    if( auto instance = fight.m_pTeri->getAsInstanceContent(); instance && !instance->getPlayers().empty() )
      instance->sendEventLogMessage( *instance->getPlayers().begin()->second, *instance, row );
  }

  void HardTrial::notice( const std::string& text ) const
  {
    for( const auto& [ id, owner ] : fight.m_pTeri->getPlayers() )
      Network::Util::Packet::sendChat( *owner, Common::ChatType::SystemMessage, text );
  }

  void HardTrial::hit( const Player& player, uint32_t amount ) const
  {
    if( player && player->isAlive() && player->getTerritoryId() == boss->getTerritoryId() )
      Common::Service< Manager::StatusEffectMgr >::ref().damage( boss, player, amount );
  }

  void HardTrial::status( const Entity::CharaPtr& target, uint16_t id, uint32_t durationMs, bool lock )
  {
    if( !target || !target->isAlive() )
      return;
    auto effect = StatusEffect::make_StatusEffect( id, boss, target, durationMs, 3000 );
    // These are encounter markers. Generic EXD lock bits on Whorl, weapon
    // stances and Causality would disable the wearer, including every cast.
    const auto flags = static_cast< uint32_t >( Common::StatusEffectFlag::LockMovement ) |
                       static_cast< uint32_t >( Common::StatusEffectFlag::LockActions );
    const auto locks = flags | static_cast< uint32_t >( Common::StatusEffectFlag::LockControl );
    effect->setFlag( ( effect->getFlag() & ~locks ) | ( lock ? flags : 0u ) );
    // March buffs the role attacks too. Only the two tank guards swing.
    if( zone == 207 && id == 403 )
      effect->setModifier( Common::ParamModifier::DamageDealtPercent, 20 );
    if( id == 62 ) // Granite Gaol's cleansable Damage Down
    {
      effect->setFlag( effect->getFlag() | static_cast< uint32_t >( Common::StatusEffectFlag::CanDispel ) |
                       static_cast< uint32_t >( Common::StatusEffectFlag::DebuffCategory ) |
                       static_cast< uint32_t >( Common::StatusEffectFlag::RemoveOnDeath ) );
      effect->setModifier( Common::ParamModifier::DamageDealtPercent, -20 );
    }
    target->addStatusEffect( effect );
    if( std::none_of( applied.begin(), applied.end(), [&]( const Applied& entry ){
        return entry.status == id && entry.target.lock() == target;
      } ) )
      applied.push_back( { target, id, boss->getId() } );
  }

  void HardTrial::remove( const Entity::CharaPtr& target, uint16_t id )
  {
    if( target )
      target->removeSingleStatusEffectById( id, boss->getId() );
  }

  bool HardTrial::circle( uint32_t action, Point pos, uint16_t potency )
  {
    for( size_t i = 0; i < boss->getSubActorCount(); ++i )
    {
      auto emitter = boss->getSubActor( "Field" + std::to_string( i ) );
      if( !emitter || !emitter->actorId || emitter->pAction )
        continue;
      // A client resolves caster-relative effects (notably knockback)
      // from the helper's position. Move it before sending the cast.
      if( emitter->pos.x != pos.x || emitter->pos.z != pos.z || emitter->pos.y != pos.y )
      {
        emitter->pos = pos;
        Common::Service< WorldServer >::ref().queueForPlayers( boss->getInRangePlayerIds(),
          Network::Packets::WorldPackets::Server::makeWarp( emitter->actorId, Common::WARP_TYPE_NON, pos, emitter->rot ) );
      }
      if( !Common::Service< Manager::ActionMgr >::ref().handleSubActorAction( *boss, *emitter, action, 0, pos, potency ) )
        return false;
      record( action );
      return true;
    }
    return false;
  }

  bool HardTrial::signal( const Enemy& source, uint32_t action, const Entity::CharaPtr& target )
  {
    static const Action::ActionEntry empty{};
    return source && target && source->isAlive() && !source->getCurrentAction() &&
      Common::Service< Manager::ActionMgr >::ref().handleTargetedAction( *source, action, target->getId(), 0, 0, &empty );
  }

  void HardTrial::avoid( Point pos, float radius, uint32_t actor )
  {
    hints.push_back( { pos, radius, false, actor } );
  }

  void HardTrial::seek( Point pos, float radius, uint32_t actor )
  {
    hints.push_back( { pos, radius, true, actor } );
  }

  float HardTrial::distance( Point a, Point b )
  {
    return std::hypot( a.x - b.x, a.z - b.z );
  }

  // Native ultimates start through the timeline. Only a completed cast unlocks
  // later mechanics. A cancelled one-shot must become eligible again.
  void HardTrial::updateTransition()
  {
    if( !transition || boss->getCurrentAction() == transition )
      return;
    const auto id = transition->getId();
    if( id == 2466 )
    {
      boss->setInvincibilityType( Common::InvincibilityNone );
      for( const auto& player : party )
        remove( player, 487 );
    }
    if( !transition->isInterrupted() && !transition->getCastTimeRest() )
    {
      completed.insert( id );
      if( id == 3731 )
        timers[ 3735 ] = now + 3300;
      if( id == 1357 )
      {
        // Hellfire interrupts the normal cycle. In both 3.3 samples
        // Incinerate returns after six seconds and Sear after seven.
        timers[ 1353 ] = now + 6000;
        timers[ 452 ] = now + 7000;
        timers[ 1354 ] = now + 11000;
        timers[ 1355 ] = now + 15600;
        timers[ 1356 ] = now + 40700;
        timers[ 457 ] = now + 23500; // leave time for the jump to the rim
        fire.afterHellfire = now + 6000;
      }
    }
    else
    {
      const auto& rules = fight.m_definition.actions.at( boss->getBNpcNameId() );
      for( size_t i = 0; i < rules.size(); ++i )
        if( rules[ i ].once && rules[ i ].rotation.front() == id )
          fight.m_actionStates[ ( static_cast< uint64_t >( boss->getId() ) << 32 ) | i ].due = now + 500;
    }
    transition.reset();
  }

  void HardTrial::travel( const Enemy& actor, Point pos, float heading, uint64_t time )
  {
    actor->setRot( heading );
    actor->setPos( pos, false );
    actor->sendPositionUpdate( time );
  }

  void HardTrial::vanish( const Enemy& actor )
  {
    if( !actor ) return;
    // A replacement may already own the layout. Retire only this entity.
    if( fight.getBNpc( actor->getLayoutId() ) == actor )
      fight.removeBNpc( actor->getLayoutId() );
    if( !actor->getHateList().empty() )
      actor->hateListClear();
    if( fight.m_pTeri->getActiveBNpcByEntityId( actor->getId() ) == actor )
      fight.m_pTeri->removeActor( actor );
  }

  void HardTrial::beginMotion( uint32_t action )
  {
    motion.action = action;
    motion.since = now;
    motion.from = boss->getPos();
    if( action == 457 || action == 1357 || action == 1385 )
    {
      motion.flags = ( Entity::Untargetable | Entity::Immobile | Entity::TurningDisabled |
                       Entity::AutoAttackDisabled ) & ~boss->getFlags();
      boss->setFlag( motion.flags );
      playTimeline( action == 1385 ? 1415 : 1396 );
    }
  }

  void HardTrial::endMotion()
  {
    if( motion.flags && boss )
      boss->removeFlag( motion.flags );
    motion = {};
  }

  void HardTrial::updateMotion()
  {
    if( !motion.action ) return;
    auto& m = motion;
    const auto center = fight.getArenaCenter();
    const auto elapsed = now - m.since;
    // Hellfire is scheduled by the nail deadline, independent of the pull
    // rotation. Never delay the cast just to finish a late jump.
    if( m.action == 1357 && !m.cast )
    {
      if( !fire.landed && now + 1100 >= fight.m_waveDeadline )
      {
        boss->warpTo( center );
        boss->removeFlag( m.flags & Entity::Invisible );
        m.flags &= ~Entity::Invisible;
        playTimeline( 1397 );
        fire.landed = true;
      }
      if( now >= fight.m_waveDeadline )
        endMotion();
      else if( !fire.landed && elapsed >= 1000 && !boss->hasFlag( Entity::Invisible ) )
      {
        m.flags |= Entity::Invisible;
        boss->setFlag( Entity::Invisible );
      }
      return;
    }
    if( m.cast )
    {
      if( m.cast->isInterrupted() )
      {
        endMotion();
        return;
      }
      if( boss->getCurrentAction() == m.cast )
        return;
      if( m.action != 457 || m.cast->getCastTimeRest() )
      {
        endMotion();
        return;
      }
      if( m.landing )
      {
        if( elapsed >= m.returnMs ) endMotion();
        return;
      }
      // Cover the full 42 yalms within the movement packet speed limit.
      // Keep the leader off the field while the remaining bodies charge.
      if( !boss->hasFlag( Entity::Invisible ) )
      {
        const float t = std::min( 1.f, static_cast< float >( elapsed > 3000 ? elapsed - 3000 : 0 ) / 1700.f );
        travel( boss, m.from + ( m.to - m.from ) * t, boss->getRot(), now );
        if( t < 1.f )
          return;
        m.flags |= Entity::Invisible;
        boss->setFlag( Entity::Invisible );
      }
      // Two seconds between lanes, then an empty arena before the landing.
      if( fire.doubles.empty() && elapsed + 1100 >= m.returnMs )
      {
        auto land = center;
        if( auto top = boss->hateListGetHighest(); top && top->isAlive() &&
            top->getTerritoryId() == boss->getTerritoryId() &&
            distance( top->getPos(), center ) <= 20.0f )
          land = top->getPos();
        else
        {
          uint32_t best{};
          for( const auto& player : party )
            if( auto hate = boss->hateListGetValue( player );
                hate > best && distance( player->getPos(), center ) <= 20.0f )
            {
              best = hate;
              land = player->getPos();
            }
        }
        land.y = center.y;
        boss->warpTo( land );
        boss->removeFlag( m.flags & Entity::Invisible );
        m.flags &= ~Entity::Invisible;
        playTimeline( 1397 );
        m.landing = true;
      }
      return;
    }
    // A denied cast must never leave the boss stuck in its staging pose.
    if( elapsed > 6500 )
    {
      endMotion();
      return;
    }
    if( m.ready ) return;
    const auto flags = Entity::Immobile | Entity::TurningDisabled | Entity::AutoAttackDisabled;
    m.flags |= flags & ~boss->getFlags();
    boss->setFlag( flags );
    if( m.action == 2466 && elapsed < 4000 )
    {
      // Shiva circles the ice, spiralling inward before Diamond Dust.
      auto offset = m.from - center;
      const float t = elapsed / 4000.f;
      const auto a = std::atan2( offset.x, offset.z ) + t * 6.2831853f;
      const auto r = ( 1.f - t ) * distance( m.from, center ) + 10.f * std::sin( t * 3.14159265f );
      travel( boss, center + Point{ r * std::sin( a ), 0, r * std::cos( a ) }, a + 1.5707963f, now );
      return;
    }
    if( m.action == 457 || m.action == 1385 )
    {
      const bool cyclone = m.action == 457;
      if( elapsed < ( cyclone ? 1000u : 1500u ) ) return;
      if( !m.arrived )
      {
        m.arrived = true;
        if( cyclone )
        {
          const auto a = count( 457 ) * 0.7853982f + 1.5707963f;
          const Point delta{ 21.f * std::sin( a ), 0.f, 21.f * std::cos( a ) };
          m.from = center + delta;
          m.to = center - delta;
          boss->setRot( std::atan2( -delta.x, -delta.z ) );
          boss->warpTo( m.from );
          playTimeline( 1397 );
        }
        else
        {
          boss->warpTo( center );
          playTimeline( 1416 );
          battleTalk( 3702 );
        }
      }
      if( elapsed < ( cyclone ? 2100u : 2600u ) ) return;
      // The scheduler skips untargetable actors. Release just our staging lock.
      boss->removeFlag( m.flags & Entity::Untargetable );
      m.flags &= ~Entity::Untargetable;
    }
    else
      boss->warpTo( center );
    m.ready = true;
  }

  bool HardTrial::allows( uint32_t action )
  {
    // Movement is dispatched on the next encounter tick, outside iteration
    // over the territory's in-range actors.
    if( zone == 207 )
      return guardAllows( action );
    if( zone == 436 )
    {
      if( action == 4933 )
        return fight.m_nextWave == 1 && !fight.m_completedWaves && timers.count( 4933 ) && now >= timers.at( 4933 );
      if( action == 4918 )
        return !fight.m_nextWave || count( 5062 );
      if( action == 4936 )
        return count( 5062 );
    }
    if( zone == 432 && count( 3735 ) && ( action == 3715 || action == 3727 ) && now < timers[ 3715 ] )
      return false;
    if( zone == 432 && action == 3735 && ( !finished( 3731 ) || now < timers[ 3735 ] ) )
      return false;
    if( zone == 432 && ( action == 3738 || action == 3739 || action == 3729 ) && !count( 3735 ) )
      return false;
    if( zone == 432 && count( 3731 ) && !count( 3735 ) && action != 3731 && action != 3735 && action != 5015 && action != 5016 )
      return false;
    if( zone == 432 && followUps && action != 5015 && action != 5016 )
      return false;
    if( zone == 292 )
    {
      if( !finished( 1357 ) && fight.m_nextWave )
      {
        // Both nail phases have one early Burst and the final cleave
        // ends well before Hellfire. Do not replay the pull rotation.
        if( now + 3300 >= fight.m_waveDeadline ||
            ( action == 1353 && now + 11000 >= fight.m_waveDeadline ) ||
            ( action == 1354 && now + 27000 >= fight.m_waveDeadline ) )
          return false;
      }
      if( action == 457 && !finished( 1357 ) &&
          ( fight.m_nextWave || boss->getHpPercent() > 85 ) )
        return false;
      if( auto next = timers.find( action ); next != timers.end() && now < next->second )
        return false;
    }
    if( zone == 294 && boss->hasFlag( Entity::Untargetable ) ) return false;
    // Aerial Blast may overlap the last surviving Razor Plumes.
    if( zone == 294 && action == 1385 && fight.m_nextWave < 2 ) return false;
    if( ( zone == 292 && action == 457 ) || ( zone == 294 && action == 1385 ) ||
        ( zone == 377 && action == 2466 ) )
    {
      if( !motion.action )
        beginMotion( action );
      return motion.action == action && motion.ready && !motion.cast;
    }
    if( motion.action )
      return false;
    if( zone == 293 && action != 1366 )
    {
      // Only dispatch the current phase's due attacks. Drop an old
      // melee swing if the tank was away for the entire window.
      const auto step = timers.find( action );
      return step != timers.end() && now >= step->second && now - step->second < 3000;
    }
    if( zone == 281 && ( !count( 1860 ) || deckMoving() ) && action != 1872 && action != 1863 && action != 1875 ) return false;
    if( zone == 377 && action == 2460 && !finished( 2466 ) ) return false;
    return zone != 377 || shivaAllows( action );
  }
  void HardTrial::onCast( const Enemy& source, uint32_t action, const Entity::CharaPtr& target, uint64_t time )
  {
    record( action );
    if( motion.action == action && source == boss )
    {
      motion.cast = boss->getCurrentAction();
      motion.since = time;
      if( !motion.cast ) endMotion();
    }
    if( source == boss && ( action == 1357 || action == 1366 || action == 1385 ||
                            action == 2279 || action == 2466 || action == 3731 ) )
    {
      transition = source->getCurrentAction();
      if( !transition )
        completed.insert( action );
      else if( action == 2466 )
      {
        boss->setInvincibilityType( Common::InvincibilityIgnoreDamage );
        for( const auto& player : party )
        {
          status( player, 487, static_cast< uint32_t >( transition->getCastTimeRest() + 200 ), true );
          if( auto cast = player->getCurrentAction() )
            cast->interrupt();
        }
      }
    }
    // The wave can finish well before Chandrahas or Breach Blast. Measure
    // the next attacks from the instant raidwide, even on a delayed cast.
    if( source == boss && ( ( zone == 432 && action == 3735 ) || ( zone == 436 && action == 5062 ) ) )
    {
      const auto& rules = fight.m_definition.actions.at( boss->getBNpcNameId() );
      for( size_t i = 0; i < rules.size(); ++i )
      {
        const auto id = rules[ i ].rotation.front();
        if( id != 3729 && id != 3738 && id != 3739 && id != 4918 && id != 4936 && id != 4932 )
          continue;
        const auto delay = id == 4918 ? 15400u : id == 4932 ? 44000u : rules[ i ].initialDelayMs.value_or( 0 );
        fight.m_actionStates[ ( static_cast< uint64_t >( boss->getId() ) << 32 ) | i ].due = time + delay;
      }
    }
    if( zone == 432 && source == boss && action == 3735 )
      timers[ 3715 ] = time + 162000;
    if( zone == 432 && source == boss && ( action == 3727 || action == 3739 ) )
    {
      followAction = action == 3727 ? 3728 : 3739;
      followAt = time + ( action == 3727 ? 2700 : 2200 );
      followUps = 2;
      if( action == 3739 )
        timers[ 3739 ] = time + 19000;
    }
    if( zone == 292 && action == 457 )
    {
      // The real Ifrit owns the first lane. Later phases add one or two
      // independent, staggered lines from the perimeter through the center.
      fire.cyclone = source->getCurrentAction();
      auto radial = source->getPos() - fight.getArenaCenter();
      fire.heading = std::atan2( radial.x, radial.z );
      fire.lanes = finished( 1357 ) ? 3u : boss->getHpPercent() <= 75 ? 2u : 1u;
      fire.dashAt = time + 2000;
      motion.returnMs = 8000 + ( fire.lanes - 1 ) * 2000;
      motion.flags |= Entity::Untargetable & ~boss->getFlags();
      boss->setFlag( Entity::Untargetable );
    }
    if( zone == 292 && action == 1354 && fight.m_nextWave && !finished( 1357 ) )
      timers[ 1354 ] = fight.m_waveDeadline;
    if( zone == 292 && ( action == 1353 || action == 1354 ) && finished( 1357 ) )
      // One of each between charges. The next Cyclone re-arms both.
      timers[ action ] = UINT64_MAX;
    if( zone == 292 && action == 1355 && !party.empty() )
    {
      fire.eruption = boss->getCurrentAction();
      fire.targets.clear();
      const bool late = finished( 1357 );
      const size_t size = late ? 3 : 1;
      const auto first = count( 1355 ) % party.size();
      for( size_t i = 0; i < party.size() && fire.targets.size() < size; ++i )
      {
        auto player = party[ ( first + i ) % party.size() ];
        if( party.size() <= size || player != boss->hateListGetHighest() )
          fire.targets.push_back( player );
      }
      fire.waves = late || ( !fight.m_nextWave && boss->getHpPercent() <= 65 ) ? 3 : 1;
      fire.eruptionAt = time + 100;
      if( late )
        // First Eruption at +31.9, then another after the mixed ring
        // and Vulcan Burst. Cyclone resets this clock at the next lineup.
        timers[ 1355 ] = time + 27800;
      else if( fight.m_nextWave )
        timers[ 1355 ] = time + 24200;
      else if( fire.waves == 3 && !count( 1356 ) )
        // Both openings put the first outer ring 8.3 s after this Eruption.
        timers[ 1356 ] = time + 8300;
    }
    if( zone == 292 && action == 457 && finished( 1357 ) )
    {
      // Anchor every repeat to the actual charge so a delayed cast cannot
      // stack the mixed pattern on top of a three-wave Eruption.
      // The three post-Hellfire lineups in the longer recording are
      // about 76 s apart. Start the 2.1 s jump before the next lineup.
      timers[ 457 ] = time + 73900;
      // The first two Plumes and following Eruptions have no extra
      // cleave or knockback in either pull. Resume after the mixed ring.
      timers[ 1353 ] = time + 50000;
      timers[ 1354 ] = time + 55500;
      timers[ 452 ] = time + 12900;
      timers[ 1356 ] = time + 15200;
      timers[ 1355 ] = time + 31900;
      fire.plume = 0;
    }
    if( zone == 293 && source == boss )
    {
      if( action == 1365 || action == 1366 || action == 1361 )
        timers[ action ] = time;
      else
        timers.erase( action );
      if( action == 1362 )
      {
        // Each live, free target contributes one ground snapshot. In all
        // three 3.3 pulls Titan uses three before Fury and up to five after.
        auto targets = party;
        targets.erase( std::remove_if( targets.begin(), targets.end(), [&]( const auto& player ) {
          return fight.isCaptive( *player );
        } ), targets.end() );
        std::shuffle( targets.begin(), targets.end(), *Common::Service< Common::Random::RNGMgr >::ref().getRNGEngine() );
        const unsigned limit = finished( 1366 ) ? 5 : 3;
        for( unsigned i = 0; i < targets.size() && i < limit; ++i )
          circle( 1363, targets[ i ]->getPos(), 135 );
      }
    }
  }

  void HardTrial::ravana()
  {
    // Long pulls show three shots, then ten more from +19 s (2.2 s apart).
    auto volley = timers.find( 3739 );
    if( volley != timers.end() && now >= volley->second )
    {
      followAction = 3739;
      followAt = volley->second;
      followUps = 10;
      timers.erase( volley );
    }
    if( !followUps || now < followAt )
      return;
    if( now > followAt + 1500 )
    {
      followUps = 0;
      return;
    }
    if( !boss->getCurrentAction() &&
        Common::Service< Manager::ActionMgr >::ref().handleTargetedAction(
          *boss, followAction, boss->getId(), 0, followAction == 3728 ? 185 : 195 ) )
    {
      record( followAction );
      --followUps;
      followAt = now + ( followAction == 3728 ? 400 : 2200 );
    }
  }

  void HardTrial::ifrit()
  {
    const auto center = fight.getArenaCenter();
    // Stage all bodies together, outside the in-range iteration that starts
    // the lead cast. Each marker and damage line shares its model's origin.
    if( fire.cyclone && !fire.cyclone->isInterrupted() && fire.lanes )
    {
      for( unsigned i = 1; i < fire.lanes; ++i )
      {
        const auto angle = fire.heading + i * 0.7853982f;
        const Point delta{ 21.f * std::sin( angle ), 0, 21.f * std::cos( angle ) };
        auto from = center + delta;
        const auto rot = std::atan2( -delta.x, -delta.z );
        if( auto copy = fight.spawnParticipant( i == 1 ? 3640608u : 3640610u, 0, 0, 0, &from, rot ) )
          fire.doubles.push_back( { copy, {}, from, center - delta, fire.dashAt + ( i - 1 ) * 2000 } );
      }
      fire.lanes = 0;
    }
    for( auto it = fire.doubles.begin(); it != fire.doubles.end(); )
    {
      auto& clone = *it;
      bool cancelled = fire.cyclone->isInterrupted();
      if( !cancelled && !clone.cast && now >= clone.dashAt )
      {
        auto slot = boss->getSubActor( clone.actor->getLayoutId() == 3640608 ? "Cyclone1" : "Cyclone2" );
        if( slot && !slot->pAction )
        {
          // The boss owns the lifetime and damage. Send both the cast and
          // its impact from the visible double instead of a hidden helper.
          auto lane = *slot;
          lane.actorId = clone.actor->getId();
          lane.pos = clone.from;
          lane.rot = clone.actor->getRot();
          if( Common::Service< Manager::ActionMgr >::ref().handleSubActorAction( *boss, lane, 457, boss->getId(), lane.pos, 195 ) )
          {
            slot->pAction = clone.cast = lane.pAction;
            clone.dashAt = now + 3000;
          }
        }
        cancelled = !clone.cast && now >= clone.dashAt + 500;
      }
      if( !cancelled && ( !clone.cast || !clone.cast->isInterrupted() ) )
      {
        if( clone.cast && now >= clone.dashAt )
        {
          const float t = std::min( 1.f, ( now - clone.dashAt ) / 1700.f );
          travel( clone.actor, clone.from + ( clone.to - clone.from ) * t, clone.actor->getRot(), now );
        }
        if( !clone.cast || now < clone.dashAt + 1700 )
        {
          ++it;
          continue;
        }
      }
      vanish( clone.actor );
      it = fire.doubles.erase( it );
    }
    if( fire.doubles.empty() )
      fire.cyclone.reset();

    if( fire.eruption && fire.eruption->isInterrupted() )
      fire.waves = 0;
    if( fire.waves && now >= fire.eruptionAt )
    {
      for( const auto& player : fire.targets )
        if( player->isAlive() && player->getTerritoryId() == boss->getTerritoryId() )
          circle( 1358, player->getPos(), 150 );
      --fire.waves;
      fire.eruptionAt = now + 2000;
    }
    const bool late = finished( 1357 );
    if( motion.action || transition )
      return;
    if( !late && fight.m_nextWave && !fire.nailsShown && !boss->getCurrentAction() &&
        now + 5200 < fight.m_waveDeadline )
    {
      fire.nailsShown = true;
      playTimeline( 1398 );
      battleTalk( 2602 );
    }
    if( fire.afterHellfire && now >= fire.afterHellfire )
    {
      fire.afterHellfire = 0;
      battleTalk( 2604 );
    }
    if( !late && fight.m_nextWave && now + 5200 >= fight.m_waveDeadline && !fire.warned )
    {
      fire.warned = true;
      battleTalk( 2603 );
    }
    if( !late && fight.m_nextWave && now + 3300 >= fight.m_waveDeadline )
    {
      if( !fire.landed && !boss->getCurrentAction() && now + 1100 < fight.m_waveDeadline )
      {
        beginMotion( 1357 );
        return;
      }
      // The timer belongs to the nail wave. Do not depend on a target in
      // melee range or a timeline action that may have been used on pull.
      if( !transition && !boss->getCurrentAction() && now >= fight.m_waveDeadline )
      {
        if( !fire.landed ) boss->warpTo( center );
        if( Common::Service< Manager::ActionMgr >::ref().handleTargetedAction( *boss, 1357, boss->getId(), 0, 260 ) )
          onCast( boss, 1357, boss, now );
      }
      return;
    }
    if( ( late || boss->getHpPercent() <= 65 ) && due( 452, 0, late ? 4000 : fight.m_nextWave ? 6000 : 8000 ) )
      circle( 452, boss->getPos(), 55 );
    if( !late && ( boss->getHpPercent() > 75 || ( fight.m_nextWave && count( 1356 ) ) ) )
      return;
    // The full pattern leaves a single safe sector by the tank. Choose
    // it once, so the party and the markers use exactly the same heading.
    if( late && fire.plume == 2 && now + 3000 >= timers[ 1356 ] )
    {
      if( !fire.safeUntil )
      {
        const auto delta = boss->getPos() - center;
        fire.gap = std::atan2( delta.x, delta.z );
      }
      fire.safeUntil = now + 3100;
    }
    if( now < fire.safeUntil )
      seek( center + Point{ 15.f * std::sin( fire.gap ), 0, 15.f * std::cos( fire.gap ) }, 2.f );
    else
      fire.safeUntil = 0;
    if( !castDue( boss, 1356, 52800, 24600 ) )
      return;
    const auto phase = late ? fire.plume++ % 3 : count( 1356 ) % 2;
    if( late )
      timers[ 1356 ] = phase == 0 ? now + 8300 : phase == 1 ? now + 16600 : UINT64_MAX;
    record( 1356 );
    auto ring = [&]( unsigned size, float radius, bool leaveGap ) {
      auto delta = boss->getPos() - center;
      const auto gap = phase == 2 ? fire.gap : std::atan2( delta.x, delta.z );
      for( unsigned i = leaveGap ? 1 : 0; i < size; ++i )
      {
        const auto angle = gap + i * 6.2831853f / size;
        circle( 1359, center + Point{ radius * std::sin( angle ), 0, radius * std::cos( angle ) }, 130 );
      }
    };
    if( phase == 0 )
      ring( 8, 15.f, false );
    else if( phase == 1 )
      ring( 4, 6.f, false );
    else
    {
      ring( 8, 15.f, true );
      ring( 4, 5.f, false );
    }
  }

  struct HardTrial::Earth
  {
    struct Bomb
    {
      uint32_t layout;
      uint64_t drop, burst;
      Enemy actor{};
      bool buried{}, casting{};
    };
    std::vector< Bomb > bombs;
    unsigned phase{ 99 }, step{}, cycle{}, stomps{}, tumultCasts{};
    uint64_t origin{}, stompAt{}, prisonAt{};
    bool heartBroken{};
    std::weak_ptr< Entity::Player > marked;
    std::weak_ptr< Entity::BNpc > gaol;
  };

  void HardTrial::titan()
  {
    if( !earth ) earth = std::make_shared< Earth >();
    titanRotation();
    titanBombs();
  }

  void HardTrial::titanBombs()
  {
    auto& e = *earth;
    auto& actions = Common::Service< Manager::ActionMgr >::ref();
    // A jump retires both pending drops and live fuses from the previous platform.
    if( fight.m_jump.actor && !e.bombs.empty() )
    {
      for( auto& b : e.bombs )
      {
        if( !b.actor )
          continue;
        if( auto cast = b.actor->getCurrentAction(); cast && !cast->isInterrupted() )
          cast->interrupt();
        if( b.actor->isAlive() && fight.getBNpc( b.layout ) == b.actor )
          vanish( b.actor );
      }
      e.bombs.clear();
    }
    // An actual Bomb Boulder owns its warning, cast and impact. Bury
    // precedes Burst by 4.1 s in the ring and 4.1/4.6/5.1 in the rows.
    for( auto it = e.bombs.begin(); it != e.bombs.end(); )
    {
      auto& b = *it;
      if( !b.actor && now >= b.drop )
      {
        // A late tick must not stack consecutive drops. Shift the
        // remaining lineup together, preserving simultaneous rows.
        const auto late = now - b.drop;
        if( late )
          for( auto next = it; next != e.bombs.end(); ++next )
          {
            next->drop += late;
            next->burst += late;
          }
        b.actor = fight.spawnParticipant( b.layout, 0, 0, 0, nullptr, 0.f, boss->hateListGetHighest() );
        if( !b.actor )
        {
          it = e.bombs.erase( it );
          continue;
        }
      }
      if( b.actor && ( !b.actor->isAlive() || fight.getBNpc( b.layout ) != b.actor ) )
      {
        it = e.bombs.erase( it );
        continue;
      }
      if( b.actor && !b.actor->getCurrentAction() )
      {
        if( !b.buried )
        {
          if( actions.handleTargetedAction( *b.actor, 1051, b.actor->getId(), 0, 265 ) )
          {
            b.buried = true;
            b.burst += now - b.drop;
            record( 1051 );
          }
        }
        else if( !b.casting && now >= b.burst )
        {
          if( actions.handleTargetedAction( *b.actor, 1052, b.actor->getId(), 0, 155 ) )
          {
            b.casting = true;
            b.burst = now;
            record( 1052 );
          }
        }
        else if( b.casting && now >= b.burst + 5500 )
        {
          vanish( b.actor );
          it = e.bombs.erase( it );
          continue;
        }
      }
      ++it;
    }
  }

  void HardTrial::titanRotation()
  {
    auto& e = *earth;
    auto& actions = Common::Service< Manager::ActionMgr >::ref();
    const auto phase = finished( 1366 ) ? 4u : count( 1365 );
    const bool geocrush = fight.m_jump.cast == 1365;
    if( phase != e.phase )
    {
      if( phase == 0 ) battleTalk( 3800 );
      if( phase == 3 ) battleTalk( 3801 );
      if( phase == 4 ) battleTalk( 3803 );
      e.phase = phase;
      e.origin = phase == 0 ? start : phase == 4 ? timers[ 1366 ] : timers[ 1365 ];
      e.step = e.cycle = e.stomps = 0;
      e.tumultCasts = count( 1361 );
      for( auto id : { 643u, 1360u, 1361u, 1362u, 1364u } )
        timers.erase( id );
    }

    // The gaol survives lift-off until the red Geocrush warning.
    // Rock Throw can still resolve during the separate leap to Earthen Fury.
    const bool warning = geocrush && fight.m_jump.touchdownAt;
    if( auto gaol = e.gaol.lock(); gaol && ( warning || !fight.m_prisonLayout ) )
    {
      if( fight.m_prisonLayout == gaol->getLayoutId() )
        fight.releaseCaptive();
      if( gaol->isAlive() )
        vanish( gaol );
    }
    if( !fight.m_prisonLayout )
      e.gaol.reset();

    if( fight.m_jump.actor )
    {
      if( phase == 3 && fight.m_completedWaves && !e.heartBroken )
      {
        e.heartBroken = true;
        battleTalk( 3802 );
      }
      e.stomps = 0;
      if( geocrush )
        e.marked.reset();
    }
    // Rock Throw marks a non-tank. Capture the player's position when the
    // gaol appears, leaving time to separate it from the other players.
    if( auto victim = e.marked.lock(); victim && now >= e.prisonAt )
    {
      e.marked.reset();
      if( !fight.m_prisonLayout && std::find( party.begin(), party.end(), victim ) != party.end() )
      {
        const auto pos = victim->getPos();
        auto prison = fight.spawnParticipant( phase == 4 ? 72000502 : 4256192, 0, 0, 0, &pos, 0.f, boss->hateListGetHighest() );
        if( prison )
        {
          fight.restrain( victim, prison, 292 );
          if( fight.isCaptive( *victim ) )
          {
            // Fetters and Damage Down start together. Breaking the gaol
            // removes only Fetters, without restarting the penalty.
            if( auto effect = victim->getStatusEffectById( 62 ); !effect )
              status( victim, 62, 60000 );
            else if( effect->getSrcActorId() == boss->getId() )
              effect->refresh( 60000 );
            e.gaol = prison;
          }
          else
            vanish( prison );
        }
      }
    }
    if( fight.m_jump.actor )
      return;

    if( e.tumultCasts != count( 1361 ) )
    {
      e.tumultCasts = count( 1361 );
      e.stomps = phase == 4 ? 3 : 2;
      e.stompAt = timers[ 1361 ] + 1150;
      timers.erase( 1361 );
    }
    if( e.stomps && now >= e.stompAt && !boss->getCurrentAction() &&
        actions.handleTargetedAction( *boss, 1361, boss->getId(), 0, 120 ) )
    {
      --e.stomps;
      e.stompAt += 1150;
    }

    // Cast starts relative to pull, Geocrush begin-cast, or Earthen Fury.
    // 1051 schedules the falling boulders, independently of Titan's cast.
    struct Step { unsigned at, action; };
    static constexpr Step opener[] = { { 5000, 1360 }, { 9600, 1364 }, { 18000, 1361 } };
    static constexpr Step first[] = {
      { 9400, 1362 }, { 17500, 1360 }, { 20400, 1364 }, { 28600, 1361 }
    };
    static constexpr Step second[] = {
      { 10000, 1364 }, { 18400, 1362 }, { 25200, 1051 }, { 30100, 1360 },
      // The slower reference pull reaches Weight at +44.4 s and
      // Fetters at +53.3 s (5.5 s after the Rock Throw mark).
      { 37800, 1364 }, { 44400, 1362 }, { 47800, 645 }, { 60000, 1361 }
    };
    static constexpr Step heart[] = {
      { 12800, 645 }, { 17000, 1360 }, { 19600, 1364 }, { 27900, 1362 },
      { 36100, 1361 }, { 42800, 645 }, { 47000, 1364 }, { 55100, 1362 }
    };
    static constexpr Step final[] = {
      { 8800, 643 }, { 12900, 1361 }, { 19300, 1362 }, { 26300, 1051 },
      { 32600, 1364 }, { 38800, 1360 }, { 42900, 643 }, { 46900, 1362 },
      { 53400, 645 }, { 61900, 1364 }, { 68100, 1360 }
    };
    // Offset the last cycle boundary past Rock Buster. Mountain Buster
    // follows it four seconds later, at +72.2 s in the first repeat.
    const auto advance = [&]( const auto& steps, unsigned period ) {
      if( e.step == std::size( steps ) )
      {
        if( !period ) return;
        e.origin += period;
        e.step = 0;
        ++e.cycle;
      }
      const auto step = steps[ e.step ];
      if( now < e.origin + step.at ) return;
      if( step.action == 1051 )
      {
        if( phase == 2 && !e.cycle ) battleTalk( 3804 );
        if( auto instance = fight.m_pTeri->getAsInstanceContent(); instance && !instance->getPlayers().empty() )
          instance->sendEventLogMessage( *instance->getPlayers().begin()->second, *instance, 2146,
                                         { boss->getBNpcNameId() } );
        // Native s1fa_2 placements. Eight around the edge then center,
        // or three rows starting in the middle on the smaller platform.
        static constexpr uint32_t outer[] = { 4256198, 4256208, 4256211, 4256213, 4256214, 4256215, 4256217, 4256218, 4256219 };
        static constexpr uint32_t inner[] = { 4256220, 4256224, 4256226, 4256228, 4256229, 4256231, 4256232, 4256233, 4256219 };
        static constexpr uint32_t rows[] = { 4317361, 4256219, 4317357, 4256218, 4317336, 4256208, 4256215, 4317359, 4256213 };
        const bool lines = phase == 4 && e.cycle % 2 == 0;
        const auto* layouts = lines ? rows : phase == 4 ? inner : outer;
        // The first perimeter boulder varies. Rows always start in the
        // middle, but either outside row can be second.
        auto& rng = Common::Service< Common::Random::RNGMgr >::ref();
        const auto first = rng.getRandGenerator< unsigned >( 0, lines ? 1 : 7 ).next();
        for( unsigned i = 0; i < 9; ++i )
        {
          const auto drop = now + ( lines ? i / 3 * 1000 : i * 500 );
          unsigned slot = i;
          if( !lines && i < 8 ) slot = ( first + i ) % 8;
          if( lines && first && i >= 3 ) slot = i < 6 ? i + 3 : i - 3;
          e.bombs.push_back( { layouts[ slot ], drop, drop + 4100 + ( lines ? i / 3 * 500 : 0 ) } );
        }
      }
      else if( step.action == 645 )
      {
        if( !fight.m_prisonLayout && party.size() > 1 && now < e.origin + step.at + 2500 )
        {
          if( boss->getCurrentAction() ) return;
          auto targets = party;
          targets.erase( std::remove( targets.begin(), targets.end(), boss->hateListGetHighest() ), targets.end() );
          if( !targets.empty() )
          {
            auto& rng = Common::Service< Common::Random::RNGMgr >::ref();
            const auto victim = targets[ rng.getRandGenerator< size_t >( 0, targets.size() - 1 ).next() ];
            if( !signal( boss, 645, victim ) ) return;
            e.marked = victim;
            e.prisonAt = now + 5500;
            record( 645 );
          }
        }
      }
      else
      {
        const auto& rules = fight.m_definition.actions.at( boss->getBNpcNameId() );
        for( size_t i = 0; i < rules.size(); ++i )
          if( rules[ i ].rotation.front() == step.action )
          {
            timers[ step.action ] = now;
            fight.m_actionStates[ ( static_cast< uint64_t >( boss->getId() ) << 32 ) | i ].due = now;
            break;
          }
      }
      ++e.step;
    };
    switch( phase )
    {
      case 0: advance( opener, 24000 ); break;
      case 1: advance( first, 26000 ); break;
      case 2: advance( second, 58000 ); break;
      case 3: advance( heart, 0 ); break;
      case 4: advance( final, 63400 ); break;
    }
  }
}
