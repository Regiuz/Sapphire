#include <ScriptObject.h>
#include <Actor/Player.h>
#include <WorldServer.h>
#include <Network/PacketWrappers/RetainerListPacket.h>
#include "../../xiv_offline/OfflineMode.h"

using namespace Sapphire;

class CmnDefRetainerBell : public ScriptAPI::EventScript
{
public:
  CmnDefRetainerBell() : ScriptAPI::EventScript( 0xB000A ) {}

  void onTalk( uint32_t eventId, Entity::Player& player, uint64_t actorId ) override
  {
    using namespace Network::Packets::WorldPackets::Server;
    if( !Common::isOfflineSession() )
      return;
    eventMgr().playScene( player, eventId, 0, HIDE_HOTBAR );
    auto event = player.getEvent( eventId );
    if( !event || !event->acceptsReturn( 0 ) )
      return;
    auto& server = Common::Service< World::WorldServer >::ref();
    const auto context = player.getNextInventorySequence();
    auto summary = makeBellSummary( player.getId(), context );
    for( uint8_t slot = 0; slot < summary->data().slots; ++slot )
      server.queueForPlayer( player.getCharacterId(), makeEmptyBellSlot( player.getId(), context, slot ) );
    server.queueForPlayer( player.getCharacterId(), summary );
  }

  void onYield( uint32_t eventId, uint16_t scene, uint8_t request, Entity::Player& player,
                const std::string&, uint64_t ) override
  {
    auto event = player.getEvent( eventId );
    if( !Common::isOfflineSession() || !event || scene || !event->acceptsReturn( scene ) )
      return;
    if( request == 13 || request == 34 || request == 14 )
      eventMgr().resumeScene( player, eventId, scene, request, { 0 } );
    else
      // An empty roster has no valid selection. Never authorize a supplied ID.
      eventMgr().eventFinish( player, eventId, 1 );
  }
};

EXPOSE_SCRIPT( CmnDefRetainerBell );
