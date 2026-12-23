#pragma once

#include "ActorControlPacket.h"
#include <Network/CommonActorControl.h>
#include <Common.h>

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  inline auto makeDefeat( uint32_t victim, uint32_t killer, bool periodic )
  {
    return makeActorControl( victim, ActorControl::DefeatMsg, periodic ? Common::INVALID_GAME_OBJECT_ID : killer, killer );
  }
}
