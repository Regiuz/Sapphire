#pragma once

#include <Actor/BNpc.h>
#include <Actor/Player.h>
#include <Manager/EventMgr.h>
#include <ScriptObject.h>

namespace Sapphire::ScriptAPI
{
  // Single-objective hunts with an event item and the standard 0 / 1 / 100 / 99 scenes.
  class HuntDeliveryQuest : public QuestScript
  {
  public:
    HuntDeliveryQuest( uint32_t questId, uint32_t giver, uint32_t recipient, uint32_t enemy, uint8_t required ) :
      QuestScript( questId ),
      m_giver( giver ),
      m_recipient( recipient ),
      m_enemy( enemy ),
      m_required( required )
    {
    }

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      if( quest.getSeq() == Seq0 && actorId == m_giver )
        eventMgr().playQuestScene( player, getId(), 0, HIDE_HOTBAR, bindSceneReturn( &HuntDeliveryQuest::onOffer ) );
      else if( quest.getSeq() == SeqFinish && actorId == m_recipient )
      {
        // Older saves could reach the delivery with an empty or overfilled event stack.
        if( quest.getUI8BH() != m_required )
        {
          quest.setUI8AL( 0 );
          quest.setUI8BH( m_required );
        }
        eventMgr().playQuestScene( player, getId(), 1, HIDE_HOTBAR, bindSceneReturn( &HuntDeliveryQuest::onTrade ) );
      }
    }

    void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
    {
      if( quest.getSeq() != Seq1 || bnpc.getBNpcBaseId() != m_enemy )
        return;

      // The journal reads UI8AL during the hunt and the event inventory reads UI8BH.
      const auto count = static_cast< uint8_t >( quest.getUI8AL() + 1 );
      quest.setUI8BH( count );
      eventMgr().sendEventNotice( player, getId(), 0, 2, count, m_required );
      if( count >= m_required )
      {
        quest.setUI8AL( 0 );
        quest.setSeq( SeqFinish );
      }
      else
        quest.setUI8AL( count );
    }

  private:
    enum Sequence : uint8_t
    {
      Seq0 = 0,
      Seq1 = 1,
      SeqFinish = 255,
    };

    void onOffer( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( quest.getSeq() == Seq0 && result.errorCode == Common::EVENT_SCENE_SUCCESS && result.getResult( 0 ) == 1 )
        quest.setSeq( Seq1 );
    }

    void onTrade( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( quest.getSeq() != SeqFinish || result.errorCode != Common::EVENT_SCENE_SUCCESS )
        return;

      if( result.getResult( 0 ) == 1 )
        eventMgr().playQuestScene( player, getId(), 100, HIDE_HOTBAR, bindSceneReturn( &HuntDeliveryQuest::onReward ) );
      else
        eventMgr().playQuestScene( player, getId(), 99, NONE );
    }

    void onReward( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( quest.getSeq() == SeqFinish && result.errorCode == Common::EVENT_SCENE_SUCCESS && result.getResult( 0 ) == 1 )
        player.finishQuest( getId(), result.getResult( 1 ) );
    }

    const uint32_t m_giver;
    const uint32_t m_recipient;
    const uint32_t m_enemy;
    const uint8_t m_required;
  };
}
