#pragma once

#include "Actor/Chara.h"
#include <xiv_offline/RendererBenchmark.h>

namespace Sapphire::Entity
{
  void applyHealingEnmity( const CharaPtr& healer, const CharaPtr& recipient, int32_t enmity );

  inline void applyCombatDamage( Chara& target, const CharaPtr& source, uint32_t damage, int32_t enmity,
                                 bool broadcastUpdate, bool periodic = false )
  {
    if( !source || !target.isAlive() )
      return;

    // Death distributes credit and clears the hate list inside takeDamage.
    // Register the attacker first, including on a lethal opening hit.
    target.onActionHostile( source, enmity );
    const auto hp = World::RendererBenchmark::isActor( source->getId() ) ? target.getHp() : 0;
    target.takeDamage( damage, broadcastUpdate, source->getId(), periodic );
    if( hp && target.getHp() < hp )
      World::RendererBenchmark::recordImpact( *source, target, hp - target.getHp(), periodic );
  }
}
