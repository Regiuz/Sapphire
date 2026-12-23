#include <Event/EventHandler.h>
#include <Actor/Player.h>
#include "FreeCompany/FreeCompany.h"
#include "Manager/EventMgr.h"
#include "Manager/FreeCompanyMgr.h"
#include <ScriptObject.h>
#include <Service.h>

using namespace Sapphire;
using namespace Sapphire::World;
using namespace Sapphire::World::Manager;

// ComDefFreeCompanyReward_00100
class ComDefFreeCompanyReward : public Sapphire::ScriptAPI::EventScript
{
  public:
    ComDefFreeCompanyReward() : Sapphire::ScriptAPI::EventScript( 720996 ){}
    ~ComDefFreeCompanyReward() = default;

  //////////////////////////////////////////////////////////////////////
  // Event Handlers
  void onTalk( uint32_t eventId, Entity::Player& player, uint64_t actorId ) override
  {
    Scene00000( player );
  }

  void onYield( uint32_t eventId, uint16_t sceneId, uint8_t yieldId, Entity::Player& player, const std::string& resultString, uint64_t resultInt ) override
  {
    auto pEvent = player.getEvent( eventId );
    if( !pEvent || !pEvent->acceptsReturn( sceneId ) )
      return;

    auto& pFcMgr = Common::Service< Manager::FreeCompanyMgr >::ref();

    // yieldId == 17: status poll, valid in every scene (including 0)
    if( yieldId == 17 )
    {
      const auto eligible = ( player.getLevel() >= 25 && player.getGc() != 0 ) ? 1 : 0;
      auto pFc = pFcMgr.getPlayerFreeCompany( player.getCharacterId() );
      if( !pFc )
      {
        // no FC: all zeros, hierarchy = 0
        eventMgr().resumeScene( player, eventId, sceneId, yieldId,
          { 0, 0, 0, 0, 0, static_cast< uint32_t >( eligible ),
            0 /* hierarchy */, 0, 0, 0, 0, 0, 0, 0, 0 } );
      }
      else
      {
        eventMgr().resumeScene( player, eventId, sceneId, yieldId,
          { static_cast< uint32_t >( pFc->getFcStatus() ), pFc->getGrandCompany(),
            pFc->getHierarchyType( player.getCharacterId() ),
            static_cast< uint32_t >( pFc->getId() ), static_cast< uint32_t >( pFc->getId() >> 32 ),
            static_cast< uint32_t >( eligible ), 0, 0, 0, 0, 0, 0, 0, 0, 0 } );
      }
      return;
    }
  }

  void Scene00000( Entity::Player& player )
  {
    eventMgr().playScene( player, getId(), 0, HIDE_HOTBAR, bindSceneReturn( &ComDefFreeCompanyReward::Scene00000Return ) );
  }

  void Scene00000Return( Entity::Player& player, const Event::SceneResult& result )
  {
  }

};

EXPOSE_SCRIPT( ComDefFreeCompanyReward );
