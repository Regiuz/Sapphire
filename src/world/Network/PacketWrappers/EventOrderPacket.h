#pragma once

#include "ActorControlSelfPacket.h"
#include <Exd/ExdData.h>
#include <Network/CommonActorControl.h>

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  // Orders for shared handlers arrive on the same command as director orders.
  // Reply only to the observed handler/operation combinations.
  inline std::shared_ptr< ActorControlSelfPacket > eventOrderReply(
    Data::ExdData& exd, uint32_t actor, uint16_t territory, uint32_t instance, uint32_t handler, uint32_t order )
  {
    if( instance && handler == 0x00110001 && order == 0x80000000 )
      return makeActorControlSelf( actor, ActorControl::DirectorUpdate, handler, order, 1 );
    if( order )
      return nullptr;
    if( handler == 0x00180001 && instance >= 10001 && instance < 20000 )
      return makeActorControlSelf( actor, ActorControl::DirectorUpdate, handler );
    if( handler >> 16 == 3 )
    {
      auto node = exd.getRow< Excel::GatheringPoint >( handler & 0xFFFF );
      if( node && ( node->data().AreaId == 1 || node->data().AreaId == territory ) && node->data().Count )
        return makeActorControlSelf( actor, ActorControl::DirectorUpdate, handler, 0, 0, node->data().Count );
    }
    return nullptr;
  }
}
