#pragma once

#include <Actor/BNpc.h>
#include <Actor/Player.h>
#include <Manager/EventMgr.h>
#include <Manager/TerritoryMgr.h>
#include <ScriptObject.h>
#include <Territory/Territory.h>

namespace Sapphire::ScriptAPI
{
  // The offer and acceptance use separate scenes. A delivery may also need a
  // successful NPC trade immediately before the reward scene.
  class FieldQuest : public QuestScript
  {
  public:
    enum class TurnIn
    {
      Talk,
      Trade
    };

    FieldQuest( uint32_t questId, uint32_t giver, uint32_t recipient, uint16_t rewardScene, TurnIn turnIn = TurnIn::Talk ) :
      QuestScript( questId ),
      m_giver( giver ),
      m_recipient( recipient ),
      m_rewardScene( rewardScene ),
      m_turnIn( turnIn )
    {
    }

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      if( quest.getSeq() == Seq0 && actorId == m_giver )
        eventMgr().playQuestScene( player, getId(), 0, HIDE_HOTBAR, bindSceneReturn( &FieldQuest::onOffer ) );
      else if( quest.getSeq() == SeqFinish && actorId == m_recipient )
      {
        if( m_turnIn == TurnIn::Trade )
          eventMgr().playQuestScene( player, getId(), m_rewardScene - 1, HIDE_HOTBAR, bindSceneReturn( &FieldQuest::onTrade ) );
        else
          showReward( player );
      }
    }

  protected:
    enum Sequence : uint8_t
    {
      Seq0 = 0,
      Seq1 = 1,
      Seq2 = 2,
      SeqFinish = 255,
    };

    virtual void accept( World::Quest& quest )
    {
      quest.setSeq( Seq1 );
    }

    static bool confirmed( const Event::SceneResult& result )
    {
      return result.errorCode == Common::EVENT_SCENE_SUCCESS && result.numOfResults && result.getResult( 0 ) == 1;
    }

    void spawnEnemy( Entity::Player& player, uint32_t layoutId )
    {
      auto pZone = teriMgr().getTerritoryByGuId( player.getTerritoryId() );
      if( !pZone )
        return;

      auto pEnemy = pZone->getActiveBNpcByLayoutIdAndTriggerOwner( layoutId, player.getId() );
      if( !pEnemy )
        pEnemy = pZone->createBNpcFromLayoutId( layoutId, 0, Common::BNpcType::Enemy, player.getId() );
      if( pEnemy && !pEnemy->hateListHasActor( player.getAsPlayer() ) )
        pEnemy->hateListAdd( player.getAsPlayer(), 1 );
    }

  private:
    void onOffer( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( quest.getSeq() == Seq0 && confirmed( result ) )
        eventMgr().playQuestScene( player, getId(), 1, HIDE_HOTBAR, bindSceneReturn( &FieldQuest::onAccept ) );
    }

    void onAccept( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( quest.getSeq() == Seq0 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
        accept( quest );
    }

    void onTrade( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( quest.getSeq() == SeqFinish && confirmed( result ) )
        showReward( player );
    }

    void showReward( Entity::Player& player )
    {
      eventMgr().playQuestScene( player, getId(), m_rewardScene, HIDE_HOTBAR, bindSceneReturn( &FieldQuest::onReward ) );
    }

    void onReward( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( quest.getSeq() == SeqFinish && confirmed( result ) )
        player.finishQuest( getId(), result.getResult( 1 ) );
    }

    const uint32_t m_giver;
    const uint32_t m_recipient;
    const uint16_t m_rewardScene;
    const TurnIn m_turnIn;
  };
}
