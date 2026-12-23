#pragma once

#include <Action/CommonAction.h>
#include <Actor/Player.h>
#include <Manager/StatusEffectMgr.h>
#include <Math/CalcStats.h>
#include <StatusEffect/StatusEffect.h>
#include <Util/UtilMath.h>

namespace Sapphire::World::Action
{
  inline bool hearingSong( Entity::Chara& actor, Sapphire::StatusEffect::StatusEffect& effect, uint16_t aura )
  {
    auto source = effect.getSrcActor();
    auto bard = source ? source->getAsPlayer() : nullptr;
    auto ally = actor.getAsPlayer();
    return bard && ally && bard->isAlive() && bard->hasStatusEffect( aura ) && bard->getPartyId() &&
           bard->getPartyId() == ally->getPartyId() && bard->getTerritoryId() == actor.getTerritoryId() &&
           bard->canResolveAction( actor ) && Common::Util::distance( bard->getPos(), actor.getPos() ) <= 20.f;
  }

  inline void tickSong( Entity::Chara& actor, uint16_t aura, Manager::StatusEffectMgr& effects )
  {
    auto bard = actor.getAsPlayer();
    if( !bard || !bard->isAlive() || !bard->getMp() )
    {
      actor.removeSingleStatusEffectById( aura );
      return;
    }
    const auto level = bard->getEffectiveLevel();
    const bool ballad = aura == MagesBalladAura;
    const bool requiem = aura == FoeRequiemAura;
    const uint16_t status = requiem ? FoeRequiemStatus : ballad ? MagesBalladStatus : ArmysPaeonStatus;
    const auto drain = Math::CalcStats::calcMpRefresh( 60, level );
    const auto available = bard->getMp() + ( ballad ? Math::CalcStats::calcMpRefresh( 20, level ) : 0 );
    bard->setMp( available > drain ? available - drain : 0 );
    if( aura == ArmysPaeonAura )
      bard->setTp( std::min< uint32_t >( 1000, bard->getTp() + 30 ) );

    // Recipients carry a short lease. Battle Voice increases the effect on
    // them, without doubling the singer's own recovery or drain.
    const auto strength = ( requiem ? 10 : 30 ) * ( bard->hasStatusEffect( BattleVoiceStatus ) ? 2 : 1 );
    const auto modifier = ballad ? Common::ParamModifier::Refresh : Common::ParamModifier::TpRefresh;
    for( const auto& object : bard->getActionTargets( false ) )
    {
      auto target = object->getAsChara();
      if( !target || !target->isAlive() || !bard->canResolveAction( *target ) ||
          Common::Util::distance( bard->getPos(), target->getPos() ) > 20.f )
        continue;
      if( requiem )
      {
        if( !target->isBattleNpc() || !bard->isHostile( *target ) ) continue;
      }
      else if( !bard->getPartyId() || !target->isPlayer() || target->getAsPlayer()->getPartyId() != bard->getPartyId() ||
               target->hasStatusEffect( aura ) )
        continue;

      auto active = target->getStatusEffectById( status );
      if( active && active->getSrcActorId() != bard->getId() && active->getParam() >= strength )
        continue;
      if( active && active->getSrcActorId() == bard->getId() )
      {
        active->setParam( strength );
        if( !requiem ) active->setModifier( modifier, strength );
        active->refresh( 5000 );
        continue;
      }
      if( active ) target->removeSingleStatusEffectById( status );
      std::vector< StatusModifier > mods;
      if( !requiem ) mods.push_back( { modifier, strength } );
      effects.applyStatusEffect( bard, target, status, 5000, strength, mods, requiem ? 32770 : 32769, true );
    }
    if( !bard->getMp() ) bard->removeSingleStatusEffectById( aura );
  }
}
