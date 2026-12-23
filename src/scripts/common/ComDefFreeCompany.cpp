#include <Event/EventHandler.h>
#include <Actor/Player.h>
#include "FreeCompany/FreeCompany.h"
#include "Manager/EventMgr.h"
#include "Manager/FreeCompanyMgr.h"
#include <ScriptObject.h>
#include <Service.h>

// Script: ComDefFreeCompany_00076
// Event Name: Small Talk
// Event ID: 720972
using namespace Sapphire;
using namespace Sapphire::World;
using namespace Sapphire::World::Manager;

class ComDefFreeCompany : public Sapphire::ScriptAPI::EventScript
{
  private:
    // Basic event information 
    // Entities found in the script data of the event
    static constexpr auto FcErrGeneral = 4070;
    static constexpr auto FcHierarchyMaster = 0;
    static constexpr auto GrandCompanyInvalid = 0;
    static constexpr auto ImmortalFlames = 3;
    static constexpr auto InfoErrorFcrename = 3064;
    static constexpr auto InfoErrorGil = 3021;
    static constexpr auto InfoErrorSameName = 3051;
    static constexpr auto InfoErrorStringEnd = 3110;
    static constexpr auto InfoErrorStringStart = 3022;
    static constexpr auto Maelstrom = 1;
    static constexpr auto NpcOfGridania = 1002395;
    static constexpr auto NpcOfLimsa = 1003247;
    static constexpr auto NpcOfUldah = 1002392;
    static constexpr auto OrderOfTwinAdder = 2;

  public:
    ComDefFreeCompany() : Sapphire::ScriptAPI::EventScript( 720972 ){}; 
    ~ComDefFreeCompany() = default; 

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
            pFc->getMasterId() == player.getCharacterId() ? 0u : 2u,
            static_cast< uint32_t >( pFc->getId() ), static_cast< uint32_t >( pFc->getId() >> 32 ),
            static_cast< uint32_t >( eligible ), 0, 0, 0, 0, 0, 0, 0, 0, 0 } );
      }
      return;
    }

    if( sceneId == 0 )
    {
      eventMgr().resumeScene( player, eventId, sceneId, yieldId, { 0, 0, 0, 0, 0, 0, 0, 1, 1, 1 } );
    }
    else if( sceneId == 4 && yieldId == 19 )
    {
      auto pFc = pFcMgr.getPlayerFreeCompany( player.getCharacterId() );
      if( !pFc || !pFcMgr.submit( player ) )
        return eventMgr().resumeScene( player, eventId, sceneId, yieldId, { InfoErrorGil } );
      eventMgr().resumeScene( player, eventId, sceneId, yieldId, { 0 } );
    }
    else if( sceneId == 5 && yieldId == 18 )
    {
      auto pFc = pFcMgr.getPlayerFreeCompany( player.getCharacterId() );
      if( pFc )
        return eventMgr().resumeScene( player, eventId, sceneId, yieldId, { FcErrGeneral } );

      const auto splitPos = resultString.find( '|' );
      if( splitPos == std::string::npos || splitPos == 0 || splitPos + 1 >= resultString.size() )
        return eventMgr().resumeScene( player, eventId, sceneId, yieldId, { 4070 } );

      const auto fcName = resultString.substr( 0, splitPos );
      const auto fcTag = resultString.substr( splitPos + 1 );
      if( fcName.empty() || fcTag.empty() || fcTag.find( '|' ) != std::string::npos )
        return eventMgr().resumeScene( player, eventId, sceneId, yieldId, { 4070 } );

      if( !pFcMgr.createFreeCompany( fcName, fcTag, player ) )
        return eventMgr().resumeScene( player, eventId, sceneId, yieldId, { InfoErrorSameName } );

      eventMgr().resumeScene( player, eventId, sceneId, yieldId, { 0 } );
      pFcMgr.sendFreeCompanyStatus( player );
    }
    else if( ( sceneId == 7 || sceneId == 8 ) && !resultString.empty() )
    {
      auto pFc = pFcMgr.getPlayerFreeCompany( player.getCharacterId() );
      if( !pFc )
        return eventMgr().resumeScene( player, eventId, sceneId, yieldId, { FcErrGeneral } );
      auto name = sceneId == 8 ? resultString : pFc->getName();
      auto tag = sceneId == 7 ? resultString : pFc->getTag();
      if( !pFcMgr.renameFreeCompany( pFc->getId(), name, tag, player ) )
        return eventMgr().resumeScene( player, eventId, sceneId, yieldId, { FcErrGeneral } );
      eventMgr().resumeScene( player, eventId, sceneId, yieldId, { 0 } );
    }

    else
      eventMgr().resumeScene( player, eventId, sceneId, yieldId, { FcErrGeneral } );
  }


  private:
  //////////////////////////////////////////////////////////////////////
  // Available Scenes in this event, not necessarly all are used
  //////////////////////////////////////////////////////////////////////

  void Scene00000( Entity::Player& player )
  {
    eventMgr().playScene( player, getId(), 0, HIDE_HOTBAR, bindSceneReturn( &ComDefFreeCompany::Scene00000Return ) );
  }

  void Scene00000Return( Entity::Player& player, const Event::SceneResult& result )
  {
    switch( result.getResult( 0 ) )
    {
      case 1: Scene00001( player ); break;
      case 2: Scene00002( player ); break;
      case 3: Scene00003( player ); break;
      case 4: Scene00004( player ); break;
      case 5: Scene00005( player ); break;
      case 6: break; // exit
      case 7: Scene00007( player ); break;
      case 8: Scene00008( player ); break;
    }
  }

  //////////////////////////////////////////////////////////////////////

  void Scene00001( Entity::Player& player )
  {
    eventMgr().playScene( player, getId(), 1, HIDE_HOTBAR, bindSceneReturn( &ComDefFreeCompany::Scene00001Return ) );
  }

  void Scene00001Return( Entity::Player& player, const Event::SceneResult& result )
  {
  }

  //////////////////////////////////////////////////////////////////////

  // disband fc
  void Scene00002( Entity::Player& player )
  {
    eventMgr().playScene( player, getId(), 2, NONE, bindSceneReturn( &ComDefFreeCompany::Scene00002Return ) );
  }

  void Scene00002Return( Entity::Player& player, const Event::SceneResult& result )
  {
  }

  //////////////////////////////////////////////////////////////////////

  //change fc state
  void Scene00003( Entity::Player& player )
  {
    eventMgr().playScene( player, getId(), 3, NONE, bindSceneReturn( &ComDefFreeCompany::Scene00003Return ) );
  }

  void Scene00003Return( Entity::Player& player, const Event::SceneResult& result )
  {
  }

  //////////////////////////////////////////////////////////////////////

  // submit petition
  void Scene00004( Entity::Player& player )
  {
    eventMgr().playScene( player, getId(), 4, NONE, bindSceneReturn( &ComDefFreeCompany::Scene00004Return ) );
  }

  void Scene00004Return( Entity::Player& player, const Event::SceneResult& result )
  {
  }

  //////////////////////////////////////////////////////////////////////

  void Scene00005( Entity::Player& player )
  {
    eventMgr().playScene( player, getId(), 5, NONE, bindSceneReturn( &ComDefFreeCompany::Scene00005Return ) );
  }

  void Scene00005Return( Entity::Player& player, const Event::SceneResult& result )
  {
  }

  //////////////////////////////////////////////////////////////////////

  void Scene00006( Entity::Player& player )
  {
    eventMgr().playScene( player, getId(), 6, NONE, bindSceneReturn( &ComDefFreeCompany::Scene00006Return ) );
  }

  void Scene00006Return( Entity::Player& player, const Event::SceneResult& result )
  {
  }

  //////////////////////////////////////////////////////////////////////

  // set tag
  void Scene00007( Entity::Player& player )
  {
    eventMgr().playScene( player, getId(), 7, NONE, bindSceneReturn( &ComDefFreeCompany::Scene00007Return ) );
  }

  void Scene00007Return( Entity::Player& player, const Event::SceneResult& result )
  {
  }

  //////////////////////////////////////////////////////////////////////

  // fc rename
  void Scene00008( Entity::Player& player )
  {
    eventMgr().playScene( player, getId(), 8, NONE, bindSceneReturn( &ComDefFreeCompany::Scene00008Return ) );
  }

  void Scene00008Return( Entity::Player& player, const Event::SceneResult& result )
  {
  }

};

EXPOSE_SCRIPT( ComDefFreeCompany );