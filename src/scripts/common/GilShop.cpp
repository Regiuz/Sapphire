#include <Actor/Player.h>
#include <Manager/ShopMgr.h>
#include <ScriptObject.h>
#include <Service.h>

using namespace Sapphire;

class GilShop : public ScriptAPI::EventScript
{
public:
  GilShop() : EventScript( 0x00040000 )
  {
  }

  void onTalk( uint32_t eventId, Entity::Player& player, uint64_t actorId ) override
  {
    auto count = static_cast< uint32_t >( player.getSoldItems()->size() );
    eventMgr().playScene( player, eventId, 0, SceneFlags, { count }, [ this ]( Entity::Player& player, const Event::SceneResult& result ) {
      if( result.errorCode == Common::EVENT_SCENE_SUCCESS && result.sceneId == 0 && result.numOfResults && result.getResult( 0 ) == 1 )
        showShop( player, result.eventId );
    } );
  }

private:
  static constexpr auto SceneFlags = HIDE_HOTBAR | NO_DEFAULT_CAMERA;
  static constexpr uint16_t ShopScene = 40;

  void showShop( Entity::Player& player, uint32_t eventId )
  {
    auto& shopMgr = Common::Service< World::Manager::ShopMgr >::ref();
    auto params = shopMgr.getGilShopList( player, eventId );
    if( params.empty() )
      return;

    eventMgr().playScene( player, eventId, ShopScene, SceneFlags, std::move( params ),
                          [ this ]( Entity::Player& player, const Event::SceneResult& result ) {
                            onTransaction( player, result );
                          } );
  }

  void onTransaction( Entity::Player& player, const Event::SceneResult& result )
  {
    if( result.errorCode != Common::EVENT_SCENE_SUCCESS || result.sceneId != ShopScene ||
        result.numOfResults != 255 || result.results.size() < 7 || result.getResult( 0 ) != 0 )
      return;

    auto& shopMgr = Common::Service< World::Manager::ShopMgr >::ref();
    const auto quantity = result.getResult( 5 );
    const auto itemId = result.getResult( 6 );
    switch( result.getResult( 1 ) )
    {
      case 1:
        // The client sends the shop row index in word 3 and the displayed price in word 4.
        shopMgr.purchaseGilShopItem( player, result.eventId, result.getResult( 3 ), itemId, quantity );
        break;
      case 2:
        if( result.actorId != player.getId() )
          shopMgr.sellGilShopItem( player, result.getResult( 2 ), result.getResult( 3 ), itemId, quantity );
        break;
      default:
        return;
    }
    showShop( player, result.eventId );
  }
};

EXPOSE_SCRIPT( GilShop );
