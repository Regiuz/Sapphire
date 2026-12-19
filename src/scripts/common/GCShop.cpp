#include <Actor/Player.h>
#include <Exd/ExdData.h>
#include <Manager/EventMgr.h>
#include <Manager/ShopMgr.h>
#include <Network/Util/PacketUtil.h>
#include <ScriptObject.h>
#include <Service.h>

using namespace Sapphire;

class GCShop : public ScriptAPI::EventScript
{
public:
  GCShop() : EventScript( 0x00160000 ) {}

  void onTalk( uint32_t id, Entity::Player& player, uint64_t actorId ) override
  {
    auto& exd = Common::Service< Data::ExdData >::ref();
    auto npc = exd.getRow< Excel::ENpcBase >( eventMgr().getActorBaseId( static_cast< uint32_t >( actorId ) ) );
    auto shop = exd.getRow< Excel::GCShop >( id );
    if( !npc || !shop || !shop->data().GrandCompany )
      return;
    for( const auto& handler : npc->data().EventHandler )
    {
      if( handler.EventHandler == id )
      {
        eventMgr().playScene( player, id, 0, Flags, bindSceneReturn( &GCShop::onGreeting ) );
        return;
      }
    }
  }

private:
  using Shop = World::Manager::ShopMgr;
  static constexpr auto Flags = HIDE_HOTBAR | NO_DEFAULT_CAMERA;

  void onGreeting( Entity::Player& player, const Event::SceneResult& result )
  {
    // Scene 0 handles the foreign-company greeting locally. Only members open the exchange.
    if( result.errorCode == Common::EVENT_SCENE_SUCCESS && result.eventId == getId() + player.getGc() )
      show( player, result.eventId, Shop::ExchangeResult::Success );
  }

  void show( Entity::Player& player, uint32_t id, Shop::ExchangeResult status )
  {
    eventMgr().playScene( player, id, 10, Flags, { static_cast< uint32_t >( status ) },
                          bindSceneReturn( &GCShop::onExchange ) );
  }

  void onExchange( Entity::Player& player, const Event::SceneResult& result )
  {
    if( result.errorCode != Common::EVENT_SCENE_SUCCESS || result.numOfResults != 7 || result.results.size() < 7 )
      return;

    // Close flag, subrow, item, total seals, company, quantity, category.
    const auto& args = result.results;
    if( args[ 0 ] || args[ 4 ] != player.getGc() )
      return;
    auto& shops = Common::Service< Shop >::ref();
    auto status = shops.exchangeSeals( player, result.eventId, args[ 6 ], args[ 1 ], args[ 2 ], args[ 5 ], args[ 3 ] );
    if( status == Shop::ExchangeResult::Unavailable )
      Network::Util::Packet::sendChat( player, Common::ChatType::SystemMessage, "This exchange is unavailable." );
    show( player, result.eventId, status );
  }
};

EXPOSE_SCRIPT( GCShop );
