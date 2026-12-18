#pragma once

#include "Actor/Chara.h"
#include "Network/Util/PacketUtil.h"
#include <Network/CommonActorControl.h>

namespace Sapphire::Entity
{
  inline void applyCombatDamage( Chara& target, const CharaPtr& source, uint32_t damage, int32_t enmity,
                                 bool broadcastUpdate, bool periodic = false )
  {
    if( !target.isAlive() )
      return;

    // Death distributes credit and clears the hate list inside takeDamage.
    // Register the attacker first, including on a lethal opening hit.
    target.onActionHostile( source, enmity );
    target.takeDamage( damage, broadcastUpdate );
    if( target.isBattleNpc() && !target.isAlive() )
      Network::Util::Packet::sendActorControl( target.getInRangePlayerIds(), target.getId(),
                                               Network::ActorControl::DefeatMsg,
                                               periodic ? Common::INVALID_GAME_OBJECT_ID : source->getId(), source->getId() );
  }
}
