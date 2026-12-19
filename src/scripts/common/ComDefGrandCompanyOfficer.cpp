#include <Actor/Player.h>
#include <Manager/EventMgr.h>
#include <Manager/ShopMgr.h>
#include <Network/Util/PacketUtil.h>
#include <ScriptObject.h>
#include <Service.h>

using namespace Sapphire;

class ComDefGrandCompanyOfficer : public ScriptAPI::EventScript
{
public:
  ComDefGrandCompanyOfficer() : EventScript( 720969 ) {}

  void onTalk( uint32_t eventId, Entity::Player& player, uint64_t actorId ) override
  {
    if( companyOf( actorId ) )
      eventMgr().playScene( player, eventId, 0, HIDE_HOTBAR, bindSceneReturn( &ComDefGrandCompanyOfficer::onGreeting ) );
  }

private:
  static constexpr uint32_t SupplyDuty = 720971;

  uint8_t companyOf( uint64_t actorId )
  {
    switch( eventMgr().getActorBaseId( static_cast< uint32_t >( actorId ) ) )
    {
      case 1002388: return 1;
      case 1002394: return 2;
      case 1002391: return 3;
      default: return 0;
    }
  }

  static bool answered( const Event::SceneResult& result )
  {
    return result.errorCode == Common::EVENT_SCENE_SUCCESS && result.numOfResults == 1 && !result.results.empty();
  }

  void onGreeting( Entity::Player& player, const Event::SceneResult& result )
  {
    if( !answered( result ) )
      return;
    if( result.getResult( 0 ) == 1 && player.getGc() == companyOf( result.actorId ) )
      eventMgr().playScene( player, getId(), 1, HIDE_HOTBAR, bindSceneReturn( &ComDefGrandCompanyOfficer::onMenu ) );
    else if( result.getResult( 0 ) == 2 )
      Network::Util::Packet::sendChat( player, Common::ChatType::SystemMessage, "Grand Company transfers are unavailable." );
  }

  void onMenu( Entity::Player& player, const Event::SceneResult& result )
  {
    if( !answered( result ) || player.getGc() != companyOf( result.actorId ) )
      return;
    switch( result.getResult( 0 ) )
    {
      case 1:
        Network::Util::Packet::sendChat( player, Common::ChatType::SystemMessage,
          "Supply and provisioning missions are available for viewing only. Deliveries are unavailable." );
        eventMgr().eventStart( player, result.actorId, SupplyDuty, Event::EventHandler::Nest, 0, 0 );
        eventMgr().playScene( player, SupplyDuty, 0, HIDE_HOTBAR, bindSceneReturn( &ComDefGrandCompanyOfficer::onSupply ) );
        break;
      case 2:
        eventMgr().playScene( player, getId(), 2, NONE, bindSceneReturn( &ComDefGrandCompanyOfficer::onPromotion ) );
        break;
      case 3:
        eventMgr().playScene( player, getId(), 3, NONE );
        break;
    }
  }

  void onPromotion( Entity::Player& player, const Event::SceneResult& result )
  {
    if( !answered( result ) || result.getResult( 0 ) != 1 || player.getGc() != companyOf( result.actorId ) )
      return;
    if( !Common::Service< World::Manager::ShopMgr >::ref().promote( player ) )
    {
      Network::Util::Packet::sendChat( player, Common::ChatType::SystemMessage, "You do not meet the requirements for promotion." );
      return;
    }
    eventMgr().playScene( player, getId(), 4, NONE, bindSceneReturn( &ComDefGrandCompanyOfficer::onRankReward ) );
  }

  void onRankReward( Entity::Player& player, const Event::SceneResult& result )
  {
    if( !answered( result ) )
      return;
    if( result.getResult( 0 ) == 1 )
      eventMgr().playScene( player, getId(), 5, FADE_OUT | HIDE_UI );
    else if( result.getResult( 0 ) == 2 )
      eventMgr().playScene( player, getId(), 6, FADE_OUT | HIDE_UI );
    else if( result.getResult( 0 ) == 3 )
      eventMgr().playScene( player, getId(), 9, FADE_OUT | HIDE_UI );
    else if( result.getResult( 0 ) == 4 )
      eventMgr().playScene( player, getId(), 10, FADE_OUT | HIDE_UI );
  }

  void onSupply( Entity::Player& player, const Event::SceneResult& result )
  {
    if( result.errorCode == Common::EVENT_SCENE_SUCCESS && result.numOfResults > 1 )
      eventMgr().playScene( player, SupplyDuty, 2, HIDE_HOTBAR );
  }
};

EXPOSE_SCRIPT( ComDefGrandCompanyOfficer );
