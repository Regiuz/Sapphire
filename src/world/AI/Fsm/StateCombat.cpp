#include "StateCombat.h"
#include "Actor/BNpc.h"
#include "Actor/Player.h"
#include "Logging/Logger.h"
#include <Service.h>
#include <Util/UtilMath.h>

#include <Manager/TerritoryMgr.h>
#include <Manager/PlayerMgr.h>
#include <Territory/Territory.h>
#include <Navi/NaviProvider.h>

using namespace Sapphire::World;

void AI::Fsm::StateCombat::onUpdate( Entity::GameObjectPtr& pEntity, uint64_t tickCount )
{
  auto& teriMgr = Common::Service< World::Manager::TerritoryMgr >::ref();
  auto pZone = teriMgr.getTerritoryByGuId( pEntity->getTerritoryId() );

  if( !pZone )
  {
    auto pos = pEntity->getPos();
    Logger::debug( "[StateCombat] onUpdate: Territory {} not found for BNpc {} Pos {} {} {}", pEntity->getTerritoryId(), pEntity->getId(),
                   pos.x, pos.y, pos.z);
    return;
  }
  auto pNaviProvider = pZone->getNaviProvider();

  if( auto pBNpc = pEntity->getAsBNpc() )
  {
    auto& bnpc = *pBNpc;
    if( bnpc.hasStatusEffectByFlag( Sapphire::Common::StatusEffectFlag::LockControl ) )
    {
      if( pNaviProvider && bnpc.getAgentId() != -1 && bnpc.getNaviIsPathing() )
      {
        pNaviProvider->resetMoveTarget( bnpc.getAgentId() );
        bnpc.setNaviIsPathing( false );
      }
      return;
    }

    bool hasQueuedAction = bnpc.hasAction();

    if( hasQueuedAction )
      return;

    auto pHatedActor = bnpc.hateListGetHighest();
    if( !pHatedActor )
      return;

    auto ignoreObstacles = bnpc.getController() && bnpc.getController()->getPath().m_flags & AI::Controller::Controller::PathFlags::IgnoreObstacles;

    // deaggro if target is dead, not in zone, or unreachable
    if( !pHatedActor->isAlive() || bnpc.getTerritoryId() != pHatedActor->getTerritoryId() ||
      ( pNaviProvider && !pNaviProvider->isPointReachable( bnpc.getPos(), pHatedActor->getPos(), ignoreObstacles ) && !bnpc.hasFlag( Entity::NoDeaggro ) )  )
    {
      bnpc.deaggro( pHatedActor );
      pHatedActor = bnpc.hateListGetHighest();
    }

    if( !pHatedActor )
      return;

    auto distance = Common::Util::distance( bnpc.getPos(), pHatedActor->getPos() );

    // All possibilities to automatically lose aggro go here
    // todo: use status flags here instead of bnpc flags?
    if( !bnpc.hasFlag( Entity::NoDeaggro ) )
    {
      auto pInstance = pZone->getAsInstanceContent();
      // dungeon mobs dont spawn leash
      if( !pInstance )
      {
        if( bnpc.hasFlag( Entity::Immobile ) && distance > 40.0f )
        {
          bnpc.deaggro( pHatedActor );
        }
        else if( distance > 80.0f )
        {
          bnpc.deaggro( pHatedActor );
        }
      }
    }
    auto dtMove = tickCount - m_lastMoveTime;
    auto dtRot = tickCount - m_lastRotTime;
    if( dtRot == tickCount )
      dtRot = 300;

    float targetRadius = pHatedActor->getRadius();
    float stopDistance = targetRadius + bnpc.getNaviTargetReachedDistance() + bnpc.getCombatRange();
    float startDistance = stopDistance + 0.5f;

    bool isPathing = bnpc.getNaviIsPathing();

    // movement
    if( !bnpc.hasFlag( Entity::Immobile ) && !hasQueuedAction )
    {
      if( distance > startDistance )
      {
        // Start chasing immediately. Only replan a live route when the target moves.
        if( !isPathing || ( dtMove >= 250 && Common::Util::distance( bnpc.getNaviMoveTarget(), pHatedActor->getPos() ) > 0.25f ) )
        {
          if( pNaviProvider )
            pNaviProvider->setMoveTarget( bnpc.getAgentId(), pHatedActor->getPos() );

          bnpc.moveTo( *pHatedActor );
          m_lastMoveTime = tickCount;
        }
      }
      else if( isPathing && distance <= stopDistance )
      {
        if( pNaviProvider )
          pNaviProvider->resetMoveTarget( bnpc.getAgentId() );
        bnpc.setNaviIsPathing( false );
      }
    }

    // ensure navi pos == bnpc pos
    if( bnpc.getAgentId() != -1 )
    {
      auto pos = pNaviProvider->getAgentPos( bnpc.getAgentId() );
      auto myPos = bnpc.getPos();
      if( ( pos.x != myPos.x || pos.y != myPos.y || pos.z != myPos.z ) )
      {
        bnpc.setPos( pos );
      }
    }

    // rotation
    if( !bnpc.hasFlag( Entity::TurningDisabled ) && !hasQueuedAction )
    {
      if( dtRot >= 300 )
      {
        Common::Vector3 lookAtPos = pHatedActor->getPos();

        // If moving and outside combat range, face the movement direction (Navi Agent)
        if( isPathing && distance > stopDistance && bnpc.getAgentId() != -1 )
        {
          auto naviPos = pNaviProvider->getAgentPos( bnpc.getAgentId() );
          float dx = naviPos.x - bnpc.getPos().x;
          float dz = naviPos.z - bnpc.getPos().z;
          // Only use heading if we actually moved enough to have a valid vector
          if( ( dx * dx + dz * dz ) > 0.0001f )
          {
            lookAtPos = naviPos;
          }
        }

        bnpc.face( lookAtPos );
        bnpc.sendPositionUpdate( tickCount );
        m_lastRotTime = tickCount;
      }
    }

    // combat
    if( !hasQueuedAction && distance <= startDistance )
    {
      bnpc.processGambits( tickCount );

      // in combat range. ATTACK!
      if( !bnpc.hasFlag( Entity::BNpcFlag::AutoAttackDisabled ) && bnpc.isFacingTarget( *pHatedActor, 0.99f ) )
      {
        bnpc.autoAttack( pHatedActor );
      }
    }
  }
  m_lastTick = tickCount;
}

void AI::Fsm::StateCombat::onEnter( Entity::GameObjectPtr& pEntity )
{
  auto npc = pEntity->getAsBNpc();
  if( !npc || !npc->isAlive() )
    return;
  npc->setState( Entity::BNpcState::Combat );
  npc->setNaviIsPathing( false );
  // Updating the agent parameters resubmits its route. Set the run speed once.
  auto zone = Common::Service< Manager::TerritoryMgr >::ref().getTerritoryByGuId( npc->getTerritoryId() );
  if( zone && zone->getNaviProvider() && npc->getAgentId() != -1 )
    zone->getNaviProvider()->updateAgentParameters( npc->getAgentId(), npc->getRadius(), true, npc->getRunSpeed() );
}

void AI::Fsm::StateCombat::onExit( Entity::GameObjectPtr& pEntity )
{
  if( auto pBNpc = pEntity->getAsBNpc() )
  {
    auto& bnpc = *pBNpc;

    bnpc.hateListClear();
    bnpc.changeTarget( Common::INVALID_GAME_OBJECT_ID64 );
    bnpc.setStance( Common::Stance::Passive );
    bnpc.setOwner( nullptr );
  }
}
