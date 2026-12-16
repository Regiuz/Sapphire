#include <Actor/BNpc.h>
#include <Actor/Player.h>
#include <Manager/EventMgr.h>
#include <ScriptObject.h>
#include <array>

using namespace Sapphire;

// A Soldier's Breakfast
class SubFst031 : public ScriptAPI::QuestScript
{
public:
  SubFst031() : QuestScript( 65661 )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( actorId == Pauline )
    {
      if( quest.getSeq() == Seq0 )
        eventMgr().playQuestScene( player, getId(), 0, HIDE_HOTBAR, bindSceneReturn( &SubFst031::onOffer ) );
      else if( quest.getSeq() == Seq2 )
        eventMgr().playQuestScene( player, getId(), 7, HIDE_HOTBAR, bindSceneReturn( &SubFst031::onReport ) );
    }
    else if( actorId == TsubhKhamazom && quest.getSeq() == SeqFinish )
      eventMgr().playQuestScene( player, getId(), 8, HIDE_HOTBAR, bindSceneReturn( &SubFst031::onTrade ) );
    else if( quest.getSeq() == Seq1 && quest.getUI8BH() < EggCount )
    {
      // The egg scenes and journal flags are both numbered 1 through 6.
      for( uint8_t egg = 1; egg <= Eggs.size(); ++egg )
      {
        if( actorId != Eggs[ egg - 1 ] || quest.getBitFlag8( egg ) )
          continue;

        eventMgr().eventActionStart( player, getId(), EventActionSearch,
          [ this, egg ]( Entity::Player& player, uint32_t eventId, uint64_t additional )
          {
            eventMgr().playQuestScene( player, eventId, egg, NONE, bindSceneReturn( &SubFst031::onGather ) );
          }, nullptr, 0 );
        break;
      }
    }
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
  {
    if( quest.getSeq() != Seq1 || quest.getUI8AL() >= AnoleCount ||
        bnpc.getBNpcBaseId() != 142 || bnpc.getBNpcNameId() != 120 )
      return;

    quest.setUI8AL( quest.getUI8AL() + 1 );
    eventMgr().sendEventNotice( player, getId(), 1, 2, quest.getUI8AL(), AnoleCount );
    checkQuestCompletion( quest );
  }

private:
  enum Sequence : uint8_t
  {
    Seq0 = 0,
    Seq1 = 1,
    Seq2 = 2,
    SeqFinish = 255,
  };

  static constexpr uint32_t Pauline = 1000685;
  static constexpr uint32_t TsubhKhamazom = 1000408;
  static constexpr uint32_t EventActionSearch = 1;
  static constexpr uint8_t EggCount = 4;
  static constexpr uint8_t AnoleCount = 6;
  static constexpr std::array< uint32_t, 6 > Eggs{ 2000010, 2000011, 2000012, 2000013, 2000014, 2000150 };

  void onOffer( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq0 && result.errorCode == Common::EVENT_SCENE_SUCCESS && result.getResult( 0 ) == 1 )
      quest.setSeq( Seq1 );
  }

  void onGather( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() != Seq1 || result.errorCode != Common::EVENT_SCENE_SUCCESS ||
        result.sceneId < 1 || result.sceneId > Eggs.size() || quest.getUI8BH() >= EggCount )
      return;

    const auto egg = static_cast< uint8_t >( result.sceneId );
    if( quest.getBitFlag8( egg ) || eventMgr().getActorBaseId( static_cast< uint32_t >( result.actorId ) ) != Eggs[ egg - 1 ] )
      return;

    quest.setBitFlag8( egg, true );
    quest.setUI8BH( quest.getUI8BH() + 1 );
    quest.setUI8BL( quest.getUI8BH() );
    eventMgr().sendEventNotice( player, getId(), 0, 2, quest.getUI8BH(), EggCount );
    checkQuestCompletion( quest );
  }

  void checkQuestCompletion( World::Quest& quest )
  {
    if( quest.getUI8AL() >= AnoleCount && quest.getUI8BH() >= EggCount )
    {
      quest.setUI8AL( 0 );
      quest.setSeq( Seq2 );
    }
  }

  void onReport( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq2 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
      quest.setSeq( SeqFinish );
  }

  void onTrade( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() != SeqFinish || result.errorCode != Common::EVENT_SCENE_SUCCESS )
      return;

    if( result.getResult( 0 ) == 1 )
      eventMgr().playQuestScene( player, getId(), 88, HIDE_HOTBAR, bindSceneReturn( &SubFst031::onReward ) );
    else
      eventMgr().playQuestScene( player, getId(), 87, NONE );
  }

  void onReward( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == SeqFinish && result.errorCode == Common::EVENT_SCENE_SUCCESS && result.getResult( 0 ) == 1 )
      player.finishQuest( getId(), result.getResult( 1 ) );
  }
};

EXPOSE_SCRIPT( SubFst031 );
