#pragma once

#include "Actor/Chara.h"

namespace Sapphire::Entity
{
  void applyHealingEnmity( const CharaPtr& healer, const CharaPtr& recipient, int32_t enmity );

  bool canHitQarnTarget( Chara& target, const Chara& source );

  inline void applyCombatDamage( Chara& target, const CharaPtr& source, uint32_t damage, int32_t enmity,
                                 bool broadcastUpdate, bool periodic = false )
  {
    if( !source || !target.isAlive() )
      return;

    if( target.getTerritoryTypeId() == 163 && target.isBattleNpc() && !canHitQarnTarget( target, *source ) )
      return;

    // Death distributes credit and clears the hate list inside takeDamage.
    // Register the attacker first, including on a lethal opening hit.
    target.onActionHostile( source, enmity );
    const auto hp = target.getHp();
    target.takeDamage( damage, broadcastUpdate, source->getId(), periodic );
    // A direct hit (including an auto-attack) breaks an existing Bind.
    // Fluid Aura applies its own Bind after its damage resolves.
    if( !periodic && target.isBattleNpc() && target.isAlive() && target.getHp() < hp && target.hasStatusEffect( 13 ) )
      target.removeSingleStatusEffectById( 13 );
  }
}
