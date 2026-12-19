#pragma once

#include "Manager/EventMgr.h"
#include <Actor/Player.h>
#include <Actor/BNpc.h>
#include <ScriptObject.h>
#include <Service.h>

namespace Sapphire::ScriptAPI
{
  class CompanyOath : public QuestScript
  {
  public:
    CompanyOath( uint32_t id, uint32_t officer, uint8_t company ) :
      QuestScript( id ),
      m_officer( officer ),
      m_company( company )
    {
    }

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      if( quest.getSeq() == 0 && actorId == m_officer && !player.getGc() )
        Scene00000( quest, player );
      else if( quest.getSeq() == 255 && actorId == 1005012 && player.getGc() == m_company )
        Scene00003( quest, player );
    }

  private:
    const uint32_t m_officer;
    const uint8_t m_company;

    void Scene00000( World::Quest& quest, Entity::Player& player )
    {
      eventMgr().playQuestScene( player, getId(), 0, HIDE_HOTBAR, bindSceneReturn( &CompanyOath::Scene00000Return ) );
    }

    void Scene00000Return( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( result.errorCode == Common::EVENT_SCENE_SUCCESS && result.numOfResults && result.getResult( 0 ) == 1 )
      {
        Scene00001( quest, player );
      }
    }

    void Scene00001( World::Quest& quest, Entity::Player& player )
    {
      eventMgr().playQuestScene( player, getId(), 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI, bindSceneReturn( &CompanyOath::Scene00001Return ) );
    }

    void Scene00001Return( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( result.errorCode == Common::EVENT_SCENE_SUCCESS )
        Scene00002( quest, player );
    }

    void Scene00002( World::Quest& quest, Entity::Player& player )
    {
      eventMgr().playQuestScene( player, getId(), 2, HIDE_HOTBAR );
      auto event = player.getEvent( getId() );
      if( !event )
        return;

      // GrandCompanyAssignment yields before ScreenGC reads the player's company
      // and rank. Queue both updates before EventMgr resumes the ceremony.
      event->setSceneYieldCallback(
        [ id = quest.getId(), company = m_company ]( Entity::Player& player, uint8_t request,
                                                    const std::vector< uint32_t >& args ) -> std::vector< uint32_t >
        {
          constexpr uint8_t grandCompanyAssignment = 230;
          if( request != grandCompanyAssignment || args.size() != 1 || args.front() != company || player.getGc() )
            return {};

          // Record the return to Minfilia now, even if the player disconnects
          // before the ceremony returns. A full journal must not strand a recruit.
          player.updateQuest( World::Quest( id, 255, 0 ) );
          if( player.hasQuest( id ) )
            player.setGrandCompany( company );
          return {};
        } );
    }

    void Scene00003( World::Quest& quest, Entity::Player& player )
    {
      eventMgr().playQuestScene( player, getId(), 3, HIDE_HOTBAR, bindSceneReturn( &CompanyOath::Scene00003Return ) );
    }

    void Scene00003Return( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {

      if( result.errorCode == Common::EVENT_SCENE_SUCCESS && result.getResult( 0 ) == 1 )
      {
        Scene00004( quest, player );
      }
    }

    void Scene00004( World::Quest& quest, Entity::Player& player )
    {
      eventMgr().playQuestScene( player, getId(), 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI, bindSceneReturn( &CompanyOath::Scene00004Return ) );
    }

    void Scene00004Return( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( result.errorCode != Common::EVENT_SCENE_SUCCESS )
        return;

      player.finishQuest( getId() );
      warpMgr().requestWarp( player, Common::WarpType::WARP_TYPE_NORMAL, { 29.3651f, 1.f, -0.0461532f }, 1.52733f );//Manual Pos
    }
  };
}
