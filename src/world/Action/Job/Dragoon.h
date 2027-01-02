#pragma once

#include <Action/Action.h>
#include <Action/AdditionalActions.h>
#include <Actor/BNpc.h>
#include <Actor/Player.h>
#include <Manager/TerritoryMgr.h>
#include <Navi/NaviProvider.h>
#include <Random/RNGMgr.h>
#include <StatusEffect/StatusEffect.h>
#include <Territory/Territory.h>
#include <Util/Util.h>
#include <Util/UtilMath.h>

namespace Sapphire::World::Action::Dragoon
{
  constexpr uint16_t Jump = 92, ElusiveJump = 94, Spine = 95, Dragonfire = 96;
  constexpr uint16_t Blood = 3553, Fang = 3554, Geirskogul = 3555, Wheel = 3556;
  constexpr uint16_t Surge = 120, Dragon = 736, FangReady = 802, WheelReady = 803;
  constexpr uint32_t Buff = static_cast< uint32_t >( Common::StatusEffectFlag::BuffCategory ) |
                            static_cast< uint32_t >( Common::StatusEffectFlag::RemoveOnDeath );

  inline uint32_t remaining( const Entity::Player& player, uint16_t id )
  {
    auto effect = player.getStatusEffectById( id );
    if( !effect )
      return 0;
    const auto now = Common::Util::getTimeMs();
    const auto end = effect->getStartTimeMs() + effect->getDuration();
    return end > now ? static_cast< uint32_t >( end - now ) : 0;
  }

  inline bool canUse( Entity::Player& player, uint32_t id )
  {
    switch( id )
    {
      case Jump: case Spine: case Dragonfire: return !player.hasStatusEffect( 13 );
      case Fang: return remaining( player, Dragon ) && remaining( player, FangReady );
      case Wheel: return remaining( player, Dragon ) && remaining( player, WheelReady );
      case Geirskogul: return remaining( player, Dragon ) > 0;
      default: return true;
    }
  }

  inline bool destination( Entity::Player& player, const Common::Vector3& dest, float range = 20.f )
  {
    if( !std::isfinite( dest.x ) || !std::isfinite( dest.y ) || !std::isfinite( dest.z ) ||
        Common::Util::distance( player.getPos(), dest ) > range )
      return false;
    auto zone = Common::Service< Manager::TerritoryMgr >::ref().getTerritoryByGuId( player.getTerritoryId() );
    if( !zone ) return false;
    auto nav = zone->getNaviProvider();
    if( !nav || !nav->hasNaviMesh() )
      return std::abs( dest.y - player.getPos().y ) <= 2.f;
    const auto floor = nav->findNearestPosition( dest.x, dest.y, dest.z );
    return Common::Util::distance( floor, dest ) <= 2.f && nav->hasLineOfSight( player.getPos(), floor );
  }

  inline void retreat( Entity::Player& player )
  {
    player.removeStatusEffectById( { 13, 14 } );
    auto self = player.getAsChara();
    for( const auto& enemy : player.getHateList() )
      if( auto npc = enemy ? enemy->getAsBNpc() : nullptr )
        npc->hateListUpdate( self, -static_cast< int32_t >( npc->hateListGetValue( self ) / 2 ) );
  }

  // Called once after targeting, outside the per-victim damage loop.
  inline void onHit( Entity::Player& player, Action& action, uint16_t& potency )
  {
    if( player.getClass() != Common::ClassJob::Dragoon )
      return;
    const auto id = action.getId();
    auto builder = action.getActionResultBuilder();
    const auto time = remaining( player, Dragon );
    if( id == Jump || id == Spine )
    {
      if( time )
        potency = potency * 130 / 100;
      if( player.hasStatusEffect( Surge ) )
      {
        potency = potency * 150 / 100;
        player.removeSingleStatusEffectById( Surge );
      }
    }
    if( id == Blood || action.isWeaponskill() )
      player.removeStatusEffectById( { FangReady, WheelReady } );
    if( !time )
      return;
    if( id == Fang || id == Wheel || id == Geirskogul )
    {
      const auto duration = id == Geirskogul ? ( time > 10000 ? time - 10000 : 0 ) :
                                               std::min( time + 15000, 30000u );
      if( !duration )
        player.removeStatusEffectById( { Dragon, FangReady, WheelReady } );
      else
      {
        auto effect = player.getStatusEffectById( Dragon );
        builder->replaceStatusEffectSelf( effect, Dragon, duration, 0, {}, Buff );
      }
    }
    if( ( id == 84 || id == 88 ) && action.isCorrectCombo() && AdditionalActions::canUse( player, Fang ) )
    {
      const bool wheel = AdditionalActions::canUse( player, Wheel ) &&
                         Common::Service< Common::Random::RNGMgr >::ref().getRandGenerator< int >( 0, 1 ).next();
      builder->applyStatusEffectSelf( wheel ? WheelReady : FangReady, std::min( time, 10000u ), 0, {}, Buff, true );
    }
  }
}
