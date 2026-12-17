#pragma once

#include <array>
#include <Actor/BNpc.h>
#include <Actor/Player.h>
#include <Manager/EventMgr.h>
#include <ScriptObject.h>

namespace Sapphire::ScriptAPI
{
  // Both introductions use the same journal counters. Starting lancers meet the
  // guildmaster before the hunt, which shifts the scene and objective indices.
  class LancerTraining : public QuestScript
  {
  public:
    enum class Route
    {
      StartingClass,
      AdditionalClass
    };

    LancerTraining( uint32_t questId, Route route ) : QuestScript( questId ),
                                                      m_startingClass( route == Route::StartingClass )
    {
    }

    void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
    {
      if( player.getClass() != Common::ClassJob::Lancer )
        return;

      if( quest.getSeq() == Seq0 && actorId == ( m_startingClass ? Jillian : Ywain ) )
        eventMgr().playQuestScene( player, getId(), 0, HIDE_HOTBAR, bindSceneReturn( &LancerTraining::onOffer ) );
      else if( actorId == Ywain && m_startingClass && quest.getSeq() == Seq1 )
      {
        // The guild oath is a Yes/No choice inside the cutscene. Skipping
        // the scene before the prompt returns a cancellation with no answer.
        eventMgr().playQuestScene( player, getId(), 1, SET_BASE | HIDE_HOTBAR | DISABLE_SKIP,
                                   bindSceneReturn( &LancerTraining::onJoin ) );
      }
      else if( actorId == Ywain && quest.getSeq() == SeqFinish )
        eventMgr().playQuestScene( player, getId(), m_startingClass ? 2 : 1, HIDE_HOTBAR, bindSceneReturn( &LancerTraining::onReward ) );
    }

    void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
    {
      if( quest.getSeq() != ( m_startingClass ? Seq2 : Seq1 ) || player.getClass() != Common::ClassJob::Lancer )
        return;

      constexpr std::array< uint32_t, 3 > enemies{ 37, 49, 47 };
      constexpr uint8_t required = 3;
      std::array< uint8_t, 3 > counts{ quest.getUI8AL(), quest.getUI8BH(), quest.getUI8BL() };
      for( uint8_t i = 0; i < enemies.size(); ++i )
      {
        if( bnpc.getBNpcBaseId() != enemies[ i ] || counts[ i ] >= required )
          continue;

        ++counts[ i ];
        quest.setUI8AL( counts[ 0 ] );
        quest.setUI8BH( counts[ 1 ] );
        quest.setUI8BL( counts[ 2 ] );
        eventMgr().sendEventNotice( player, getId(), m_startingClass ? i + 1 : i, 2, counts[ i ], required );
        if( counts[ 0 ] >= required && counts[ 1 ] >= required && counts[ 2 ] >= required )
          quest.setSeq( SeqFinish );
        return;
      }
    }

  private:
    enum Sequence : uint8_t
    {
      Seq0 = 0,
      Seq1 = 1,
      Seq2 = 2,
      SeqFinish = 255,
    };

    static constexpr auto Jillian = 1000251;
    static constexpr auto Ywain = 1000254;
    const bool m_startingClass;

    void onOffer( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( quest.getSeq() == Seq0 && result.errorCode == Common::EVENT_SCENE_SUCCESS && result.getResult( 0 ) == 1 )
        quest.setSeq( Seq1 );
    }

    void onJoin( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( quest.getSeq() == Seq1 && result.errorCode == Common::EVENT_SCENE_SUCCESS &&
          result.numOfResults && result.getResult( 0 ) == 1 )
      {
        eventMgr().sendEventNotice( player, getId(), 0, 0, 0, 0 );
        quest.setSeq( Seq2 );
      }
    }

    void onReward( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
    {
      if( quest.getSeq() != SeqFinish || result.errorCode != Common::EVENT_SCENE_SUCCESS || result.getResult( 0 ) != 1 )
        return;

      if( m_startingClass )
        player.setRewardFlag( Common::UnlockEntry::HuntingLog );
      player.finishQuest( getId(), result.getResult( 1 ) );
    }
  };
}// namespace Sapphire::ScriptAPI
