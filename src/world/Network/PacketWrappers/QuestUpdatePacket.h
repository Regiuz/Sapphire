#pragma once

#include <algorithm>
#include <Exd/ExdData.h>
#include <Service.h>
#include <Notifications/PlayerEvents.h>
#include "EventNoticePacket.h"

namespace Sapphire::Network::Packets::WorldPackets::Server
{
  // The three disappearing_npc captures use Notice4(current, total, icon).
  // A quest with several items needs its script to select the right icon.
  inline uint16_t questDropIcon( Entity::Player& player, uint32_t handler, uint8_t todo )
  {
    auto row = Common::Service< Data::ExdData >::ref().getRow< Excel::Quest >( handler );
    if( !row || todo >= std::size( row->data().QuestTodo ) )
      return 0;
    const auto& sheet = row->data();
    const auto& listeners = sheet.EventListener;
    if( std::none_of( std::begin( listeners ), std::end( listeners ), [ & ]( const auto& listener ) {
          return listener.Event == Event::EventHandler::Drop && listener.Todo == todo &&
                 listener.Sequence == sheet.QuestTodo[ todo ].TodoSequence;
        } ) )
      return 0;

    uint32_t item = 0;
    for( const auto& definition : sheet.Define )
    {
      if( !definition.Value )
        continue;
      const auto name = row->getString( definition.Name );
      if( name.size() < 5 || name.compare( 0, 4, "ITEM" ) != 0 || name.find_first_not_of( "0123456789", 4 ) != std::string::npos )
        continue;
      if( item && item != definition.Value )
        return 0;
      item = definition.Value;
    }
    return item ? player.getQuestItemIcon( item ) : 0;
  }

  inline FFXIVPacketBasePtr makeQuestCountPacket( Entity::Player& player, uint32_t handler, uint8_t todo,
                                                   uint32_t count, uint32_t total )
  {
    std::vector< uint32_t > args{ count, total };
    if( const auto icon = questDropIcon( player, handler, todo ) )
    {
      args.push_back( icon );
      return std::make_shared< EventNotice4Packet >( player, handler, todo, args );
    }
    return std::make_shared< EventNotice2Packet >( player, handler, todo, args );
  }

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

    data.questInfo = player.getQuestByIndex( event.slot ).getClientQuestData();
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
      if( count > 1 )
        packets.push_back( makeQuestCountPacket( player, handler, i, count, count ) );
      else
        packets.push_back( std::make_shared< EventNotice2Packet >( player, handler, i ) );
    }
    packets.push_back( update );
    return packets;
  }
}
