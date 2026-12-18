#include "TestSuites.h"

#include <Actor/Player.h>
#include <Actor/BNpc.h>
#include <Logging/Logger.h>
#include <Service.h>
#include <Util/Util.h>
#include <Action/Action.h>
#include <Event/EventDefs.h>
#include <Manager/EventMgr.h>
#include <Network/PacketWrappers/ConditionPacket.h>

using namespace Sapphire;
using namespace Sapphire::World;
using namespace Sapphire::Network::Packets::WorldPackets::Server;

namespace Sapphire::World::Tests
{
  bool testPlayerConditions( Entity::Player& player )
  {
    using Flag = Common::PlayerCondition;
    using Handler = Event::EventHandler;
    auto& events = Common::Service< Manager::EventMgr >::ref();
    const auto initial = player.getConditions();
    if( initial[ 2 ] != 0x02 || player.isInCombat() )
      return false;
    player.setConditions( { Flag::Unconscious, Flag::Jumping, Flag::Mounting, Flag::Count, static_cast< Flag >( 255 ) } );
    if( initial != player.getConditions() )
      return false;
    player.setConditions( { Flag::InCombat, Flag::Casting, Flag::BoundByDuty, Flag::BetweenAreas } );
    player.setCondition( Flag::InCombat );
    ConditionPacket packet( player );
    const auto& data = packet.data();
    if( data.flags[ 2 ] != 0x0c || data.flags[ 3 ] != 0x04 || data.flags[ 4 ] != 0x20 || data.padding )
      return false;
    player.removeCondition( Flag::InCombat );
    player.removeCondition( Flag::BetweenAreas );
    if( !player.hasCondition( Flag::OutOfCombat ) || player.isInCombat() )
      return false;

    constexpr uint32_t talk = 0x90001;
    constexpr uint32_t nested = 0xb0001;
    constexpr uint32_t quest = 0x10001;
    events.eventStart( player, player.getId(), talk, Handler::Talk, 0, 0 );
    events.playScene( player, talk, 1, CONDITION_CUTSCENE );
    if( !player.hasCondition( Flag::InNpcEvent ) || !player.hasCondition( Flag::OccupiedInCutscene ) ||
        player.hasCondition( Flag::WatchingCutscene ) || !player.isInCutscene() )
      return false;
    events.eventStart( player, player.getId(), nested, Handler::Nest, 0, 0 );
    events.playScene( player, nested, 2, 0 );
    events.eventFinish( player, nested, 1 );
    if( !player.isInCutscene() || !player.hasCondition( Flag::Casting ) || player.getEventCount() != 1 )
      return false;
    events.eventStart( player, player.getId(), nested, Handler::Nest, 0, 0,
                       [ &events, nested ]( Entity::Player& actor, uint64_t ) {
                         events.eventStart( actor, actor.getId(), nested, Handler::Nest, 0, 0 );
                         events.playScene( actor, nested, 4, CONDITION_CUTSCENE );
                       } );
    events.eventFinish( player, nested, 1 );
    if( !player.getEvent( nested ) || !player.getEvent( nested )->isCutscene() )
      return false;
    events.eventFinish( player, nested, 1 );
    events.playScene( player, talk, 3, 0 );
    if( player.isInCutscene() || !player.isOccupiedByEvent() )
      return false;
    events.handleReturnEventScene( player, talk, 2, 0, 0, {} );
    if( !player.getEvent( talk ) || !player.getEvent( talk )->acceptsReturn( 3 ) || !player.isOccupiedByEvent() )
      return false;
    events.handleReturnEventScene( player, talk, 3, 0, 0, {} );
    if( player.isOccupiedByEvent() || !player.hasCondition( Flag::Casting ) || !player.hasCondition( Flag::BoundByDuty ) )
      return false;
    player.removeCondition( Flag::Casting );
    player.removeCondition( Flag::BoundByDuty );

    // Both cutscene variants can outlive an ordinary server event.
    for( auto flag : { Flag::WatchingCutscene, Flag::WatchingCutscene70 } )
    {
      player.setCondition( flag );
      events.eventStart( player, player.getId(), talk, Handler::Talk, 0, 0 );
      events.playScene( player, talk, 5, CONDITION_CUTSCENE );
      events.handleReturnIntAndStringEventScene( player, talk, 5, "", 0 );
      if( !player.isInCutscene() || player.hasCondition( Flag::OccupiedInCutscene ) || player.getEventCount() )
        return false;
      player.removeCondition( flag );
    }

    events.eventStart( player, player.getId(), quest, Handler::EnterTerritory, 0, 0 );
    if( !player.hasCondition( Flag::TerritoryEvent ) )
      return false;
    events.eventFinish( player, quest, 1 );
    events.eventStart( player, player.getId(), quest, Handler::Talk, 0, 0 );
    if( !player.hasCondition( Flag::InQuestEvent ) )
      return false;
    events.eventStart( player, player.getId(), talk, Handler::Talk, 0, 0 );
    events.playScene( player, talk, 1, 0 );
    events.handleReturnStringEventScene( player, talk, 1, "" );
    if( !player.hasCondition( Flag::InQuestEvent ) || player.hasCondition( Flag::InNpcEvent ) )
      return false;
    events.eventFinish( player, quest, 1 );

    for( bool interrupt : { false, true } )
    {
      events.eventStart( player, player.getId(), talk, Handler::Talk, 0, 0 );
      events.eventActionStart( player, talk, 1, nullptr, nullptr, 0 );
      auto pAction = player.getCurrentAction();
      if( !pAction || player.getConditions()[ 2 ] != 0x42 || player.hasCondition( Flag::Casting ) )
        return false;
      if( interrupt )
        pAction->interrupt();
      else
        pAction->execute();
      player.setCurrentAction( nullptr );
      if( player.getEventCount() || player.getConditions() != initial )
        return false;
    }
    Logger::info( "3.3 condition packet, nested scenes, quest occupation and event actions passed" );
    return true;
  }
}// namespace Sapphire::World::Tests
