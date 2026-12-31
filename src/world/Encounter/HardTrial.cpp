#include "HardTrial.h"
#include "Actor/Player.h"
#include "Manager/ActionMgr.h"
#include "Manager/StatusEffectMgr.h"
#include "Action/Action.h"
#include "AI/EnemySkills.h"
#include "Network/Util/PacketUtil.h"
#include "StatusEffect/StatusEffect.h"
#include "xiv_offline/OfflineParty.h"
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
      { 281, 4600253, "Leviathan" }, { 374, 4712010, "Ramuh" }, { 377, 72002401, "Shiva" }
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
    }
  }

  void HardTrial::clear()
  {
    endMotion();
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
      emitter->pos = pos;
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
      completed.insert( id );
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
      // A completed three-second Cyclone crosses its frozen attack line.
      const float t = std::min( 1.f, static_cast< float >( elapsed > 3000 ? elapsed - 3000 : 0 ) / 1500.f );
      travel( boss, m.from + ( m.to - m.from ) * t, boss->getRot(), now );
      if( t >= 1.f ) endMotion();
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
    if( m.action == 457 )
    {
      const auto a = count( 457 ) * 0.7853982f + 1.5707963f;
      const Point delta{ 18.f * std::sin( a ), 0.f, 18.f * std::cos( a ) };
      m.from = center + delta;
      m.to = center - delta;
      boss->setRot( std::atan2( -delta.x, -delta.z ) );
      boss->warpTo( m.from );
    }
    else
      boss->warpTo( center );
    m.ready = true;
  }

  bool HardTrial::allows( uint32_t action )
  {
    // Movement is dispatched on the next encounter tick, outside iteration
    // over the territory's in-range actors.
    if( ( zone == 292 && action == 457 ) || ( zone == 294 && action == 1385 ) ||
        ( zone == 377 && action == 2466 ) )
    {
      if( !motion.action )
      {
        motion.action = action;
        motion.since = now;
        motion.from = boss->getPos();
      }
      return motion.ready && !motion.cast;
    }
    if( motion.action )
      return false;
    if( zone == 293 )
    {
      if( action == 1362 ) return count( 1365 ) > 0;
      if( action == 643 ) return finished( 1366 );
    }
    if( zone == 281 && ( !count( 1860 ) || deckMoving() ) && action != 1872 ) return false;
    if( zone == 374 && action == 2277 ) return finished( 2279 );
    if( zone == 377 && ( action == 2460 || action == 2464 ) && !finished( 2466 ) ) return false;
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
                            action == 2279 || action == 2466 ) )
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
    if( zone == 292 && action == 457 )
    {
      // The real Ifrit owns the first lane. Later phases add one or two
      // independent, staggered lines from the perimeter through the center.
      fire.cyclone = source->getCurrentAction();
      auto radial = source->getPos() - fight.getArenaCenter();
      fire.heading = std::atan2( radial.x, radial.z );
      fire.lanes = finished( 1357 ) ? 3u : boss->getHpPercent() <= 75 ? 2u : 1u;
      fire.nextLane = 1;
      fire.dashAt = time + 900;
    }
    if( zone == 294 && action == 1379 && target && wind )
      strikePillar( target->getPos(), 5.f );
    if( zone == 293 && action == 1362 && !party.empty() )
    {
      // The setup animation and the independent ground impacts are different rows.
      const unsigned first = count( 1362 ) * 3;
      unsigned placed = 0;
      for( size_t i = 0; i < party.size() && placed < 4; ++i )
      {
        const auto& player = party[ ( first + i ) % party.size() ];
        if( !fight.isCaptive( *player ) && circle( 1363, player->getPos(), 135 ) )
          ++placed;
      }
    }
  }

  void HardTrial::ifrit()
  {
    for( auto it = fire.doubles.begin(); it != fire.doubles.end(); )
    {
      auto& clone = *it;
      const bool cancelled = clone.cast->isInterrupted() || ( fire.cyclone && fire.cyclone->isInterrupted() );
      if( !cancelled && now < clone.dashAt + 1500 )
      {
        if( now >= clone.dashAt )
        {
          const float t = ( now - clone.dashAt ) / 1500.f;
          travel( clone.actor, clone.from + ( clone.to - clone.from ) * t, clone.actor->getRot(), now );
        }
        ++it;
        continue;
      }
      vanish( clone.actor );
      it = fire.doubles.erase( it );
    }
    if( fire.cyclone && ( fire.cyclone->isInterrupted() || fire.nextLane >= fire.lanes ||
                          boss->getInvincibilityType() == Common::InvincibilityIgnoreDamage ) )
      fire.cyclone.reset();
    if( fire.cyclone && now >= fire.dashAt )
    {
      const auto angle = fire.heading + fire.nextLane * 3.14159265f / fire.lanes;
      const auto center = fight.getArenaCenter();
      auto lane = boss->getSubActor( "Cyclone" + std::to_string( fire.nextLane ) );
      if( lane && lane->actorId && !lane->pAction )
      {
        lane->pos = center + Point{ 18.f * std::sin( angle ), 0, 18.f * std::cos( angle ) };
        lane->rot = std::atan2( center.x - lane->pos.x, center.z - lane->pos.z );
        if( Common::Service< Manager::ActionMgr >::ref().handleSubActorAction( *boss, *lane, 457, 0, center, 195 ) )
        {
          const auto layout = fire.nextLane == 1 ? 3640608u : 3640610u;
          if( lane->pAction )
            if( auto copy = fight.spawnParticipant( layout, 0, 0, 0, &lane->pos, lane->rot ) )
              fire.doubles.push_back( { copy, lane->pAction, lane->pos, center + ( center - lane->pos ), now + 3000 } );
          ++fire.nextLane;
          fire.dashAt = now + 900;
        }
      }
    }
    if( motion.action || boss->getHpPercent() > 75 || boss->getInvincibilityType() == Common::InvincibilityIgnoreDamage ||
        ( fight.m_completedWaves && !finished( 1357 ) ) || !castDue( boss, 1356, 0, 9000 ) )
      return;
    const auto phase = finished( 1357 ) ? fire.plume++ % 3 : count( 1356 ) % 2;
    if( phase == 0 )
      timers[ 1356 ] = now + 3600;
    record( 1356 );
    const auto center = fight.getArenaCenter();
    auto ring = [&]( unsigned size, float radius, bool leaveGap ) {
      auto delta = boss->getPos() - center;
      const auto gap = std::atan2( delta.x, delta.z );
      for( unsigned i = leaveGap ? 1 : 0; i < size; ++i )
      {
        const auto angle = gap + i * 6.2831853f / size;
        circle( 1359, center + Point{ radius * std::sin( angle ), 0, radius * std::cos( angle ) }, 130 );
      }
    };
    if( phase == 0 )
      ring( 10, 15.f, false );
    else if( phase == 1 )
      ring( 5, 6.f, false );
    else
    {
      ring( 10, 15.f, true );
      ring( 5, 5.f, false );
    }
  }

  struct HardTrial::Earth
  {
    std::map< uint32_t, uint64_t > fuses;
    std::set< uint32_t > exploding;
    uint64_t patternAt{}, stompAt{};
    unsigned row{}, stomps{}, tumultCasts{}, lateTumults{};
  };

  void HardTrial::titan()
  {
    if( !earth )
      earth = std::make_shared< Earth >();
    // One timeline entry starts a burst. Geocrush and the heart phase
    // interrupt the burst rather than leaving stomps queued for touchdown.
    if( earth->tumultCasts != count( 1361 ) )
    {
      earth->tumultCasts = count( 1361 );
      const auto hits = finished( 1366 ) ? std::min( 8u, 3 + ++earth->lateTumults ) :
                        count( 1365 ) >= 2 ? 3u : 2u;
      earth->stomps = hits - 1;
      earth->stompAt = now + 900;
    }
    if( fight.m_jump.actor || boss->hasFlag( Entity::Untargetable ) )
      earth->stomps = 0;
    if( earth->stomps && now >= earth->stompAt && !boss->getCurrentAction() &&
        Common::Service< Manager::ActionMgr >::ref().handleTargetedAction( *boss, 1361, boss->getId(), 0, 120 ) )
    {
      --earth->stomps;
      earth->stompAt = now + 900;
    }
    // The first wave uses the existing destructible boulders. Each starts
    // its own fuse, and killing a boulder before its cast defuses it.
    unsigned index = 0;
    for( uint32_t layout : { 4256198, 4256211, 4256214, 4256217 } )
    {
      const auto delay = 300 + 1100 * index++;
      auto bomb = fight.getBNpc( layout );
      if( !bomb || !bomb->isAlive() )
        continue;
      auto& fuse = earth->fuses.try_emplace( layout, now + delay ).first->second;
      if( now < fuse )
        continue;
      if( bomb->getCurrentAction() )
        continue;
      if( earth->exploding.count( layout ) )
        bomb->takeDamage( bomb->getHp(), false );
      else if( Common::Service< Manager::ActionMgr >::ref().handleTargetedAction( *bomb, 1052, bomb->getId(), 0, 155 ) )
      {
        record( 1052 );
        earth->exploding.insert( layout );
        fuse = now + 5100;
      }
    }
    if( !finished( 1366 ) || boss->hasFlag( Entity::Untargetable ) || fight.m_jump.actor )
      return;
    if( due( 1052, 0, 23000 ) )
    {
      earth->row = 0;
      earth->patternAt = now;
    }
    if( now < earth->patternAt || earth->row >= 3 )
      return;
    const auto center = fight.getArenaCenter();
    const float z = earth->row == 0 ? 0.f : earth->row == 1 ? -9.f : 9.f;
    for( float x : { -9.f, 0.f, 9.f } )
      circle( 1052, center + Point{ x, 0, z }, 160 );
    ++earth->row;
    earth->patternAt = now + 1800;
  }
}
