#include "TestSuites.h"

#include <Actor/Player.h>
#include <Logging/Logger.h>
#include <Manager/EventMgr.h>
#include <Manager/ShopMgr.h>
#include <Network/PacketDef/Zone/ServerZoneDef.h>
#include <Network/PacketWrappers/EventPlayPacket.h>
#include <Script/ScriptMgr.h>
#include <Service.h>
#include <Territory/Territory.h>

using namespace Sapphire;
using namespace Sapphire::World;
using namespace Sapphire::Network::Packets::WorldPackets::Server;

namespace Sapphire::World::Tests
{
  bool testGilShops( Sapphire::Territory& zone )
  {
    auto& events = Common::Service< Manager::EventMgr >::ref();
    auto& shops = Common::Service< Manager::ShopMgr >::ref();
    auto& scripts = Common::Service< Scripting::ScriptMgr >::ref();
    auto pPlayer = Entity::make_Player();
    pPlayer->setId( 0x10000001 );
    pPlayer->setTerritoryId( zone.getGuId() );
    pPlayer->setTerritoryTypeId( zone.getTerritoryTypeId() );
    pPlayer->initInventory();

    // The Bannock's Merchant & Mender, as selected by the 3.3 client.
    constexpr uint64_t merchant = 4297529999;
    struct Category {
      uint32_t eventId;
      uint32_t count;
      uint32_t firstPrice;
    };
    const Category categories[] = { { 262225, 20, 274 }, { 262226, 10, 212 }, { 262228, 20, 85 } };
    for( const auto& category : categories )
    {
      const auto id = category.eventId;
      events.eventStart( *pPlayer, merchant, id, Event::EventHandler::Talk, 0, 0 );
      if( !scripts.onTalk( *pPlayer, merchant, id ) )
        return false;
      events.handleReturnEventScene( *pPlayer, id, 0, Common::EVENT_SCENE_SUCCESS, 1, { 1 } );
      auto pEvent = pPlayer->getEvent( id );
      if( !pEvent || !pEvent->hasPlayedScene() )
        return false;

      auto params = shops.getGilShopList( *pPlayer, id );
      const auto firstBuyback = 3 + category.count;
      if( params.size() != firstBuyback + 10 * 16 || params[ 0 ] != 1 || params[ 1 ] != category.count ||
          params[ 2 ] || params[ 3 ] != category.firstPrice ||
          std::any_of( params.begin() + firstBuyback, params.end(), []( uint32_t word ) { return word != 0; } ) )
        return false;

      pEvent->getScenePlayParams()->setParams( 40, params );
      EventPlayPacket255 packet( *pPlayer, merchant, id, 40, 0 );
      if( packet.data().paramCount != params.size() || !std::equal( params.begin(), params.end(), packet.data().params ) )
        return false;

      events.handleReturnEventScene( *pPlayer, id, 40, Common::EVENT_SCENE_ERROR_TARGET_CHANGED, 0, {} );
      if( pPlayer->getEventCount() )
        return false;
    }

    if( !shops.getGilShopList( *pPlayer, 0x4ffff ).empty() ||
        shops.purchaseGilShopItem( *pPlayer, 262226, 0, 1820, 1 ) ||
        shops.sellGilShopItem( *pPlayer, Common::Bag0, 0, 1820, 1 ) )
      return false;

    for( uint8_t i = 1; i <= 11; ++i )
      pPlayer->addSoldItem( 1820, i );
    auto params = shops.getGilShopList( *pPlayer, 262226 );
    if( pPlayer->getSoldItems()->size() != 10 || params.size() != 173 || params[ 13 ] != 1820 || params[ 14 ] != 11 ||
        params[ 15 ] != 7 || params[ 18 ] != 262226 || params[ 14 + 9 * 16 ] != 2 )
      return false;

    Logger::info( "Bannock gil shop scenes, stock prices, cancellation and buyback layout passed" );
    return true;
  }
}// namespace Sapphire::World::Tests
