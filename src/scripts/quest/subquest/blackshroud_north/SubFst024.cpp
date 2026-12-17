#include "../SearchAmbushQuest.h"

using namespace Sapphire;

// The Kindness of Strangers
class SubFst024 : public ScriptAPI::SearchAmbushQuest
{
public:
  SubFst024() : SearchAmbushQuest( 65635, Emeria, 2000009, 2313265, Seq2, 2 )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() == Seq2 && actorId == Emeria )
      eventMgr().playQuestScene( player, getId(), 4, HIDE_HOTBAR, bindSceneReturn( &SubFst024::onTrade ) );
    else if( quest.getSeq() == SeqFinish && actorId == Miounne )
      eventMgr().playQuestScene( player, getId(), 7, HIDE_HOTBAR, bindSceneReturn( &SubFst024::onReward ) );
    else
      SearchAmbushQuest::onTalk( quest, player, actorId );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
  {
    if( quest.getSeq() != Seq1 )
      return;

    SearchAmbushQuest::onBNpcKill( quest, bnpc, player );
    if( quest.getSeq() == Seq2 )
      quest.setUI8BH( 1 );
  }

private:
  static constexpr uint32_t Emeria = 1000324;
  static constexpr uint32_t Miounne = 1000100;

  void onTrade( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq2 && result.errorCode == Common::EVENT_SCENE_SUCCESS &&
        result.numOfResults && result.getResult( 0 ) == 1 )
      eventMgr().playQuestScene( player, getId(), 5, SET_BASE | HIDE_HOTBAR, bindSceneReturn( &SubFst024::onStory ) );
  }

  void onStory( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq2 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
    {
      quest.setUI8BH( 0 );
      quest.setSeq( SeqFinish );
    }
  }
};

EXPOSE_SCRIPT( SubFst024 );
