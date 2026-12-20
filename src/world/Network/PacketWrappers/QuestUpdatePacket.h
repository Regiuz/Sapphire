#pragma once

#include <Exd/ExdData.h>
#include <Service.h>
#include <Notifications/PlayerEvents.h>
#include "EventNoticePacket.h"

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  inline std::vector< FFXIVPacketBasePtr > makeQuestUpdatePackets( const World::Notifications::ActiveQuestChanged& event )
  {
    using Kind = World::Notifications::ActiveQuestChanged::Kind;
    auto& player = event.player;
    auto& notices = player.getQuestNotices( event.slot );
    auto update = makeZonePacket< FFXIVIpcQuest >( player.getId() );
    auto& data = update->data();
    data.index = event.slot;
    if( event.kind == Kind::Removed || event.kind == Kind::Completed )
    {
      notices.reset();
      data.questInfo.c.questId = 0;
      data.questInfo.c.sequence = 0xFF;
      return { update };
    }

    data.questInfo = player.getQuestByIndex( event.slot ).getQuestData();
    const auto sequence = data.questInfo.c.sequence;
    const uint32_t handler = 0x10000u | event.questId;
    auto row = Common::Service< Data::ExdData >::ref().getRow< Excel::Quest >( handler );
    if( event.kind == Kind::Added || !row )
    {
      notices.reset( event.questId, sequence );
      return { update };
    }

    // The client renders the old objective using Notice2 before it
    // replaces the journal slot. Plain objectives have no arguments.
    std::vector< FFXIVPacketBasePtr > packets;
    auto completed = notices.advance( event.questId, sequence, row->data() );
    for( uint8_t i = 0; completed; ++i, completed >>= 1 )
    {
      if( !( completed & 1 ) )
        continue;
      const auto count = row->data().QuestTodo[ i ].CountableNum;
      std::vector< uint32_t > args;
      if( count > 1 )
        args = { count, count };
      packets.push_back( std::make_shared< EventNotice2Packet >( player, handler, i, args ) );
    }
    packets.push_back( update );
    return packets;
  }
}
