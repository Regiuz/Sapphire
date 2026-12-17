#include "../SearchAmbushQuest.h"

using namespace Sapphire;

// The Valued Vilekin
class SubFst028 : public ScriptAPI::SearchAmbushQuest
{
public:
  SubFst028() : SearchAmbushQuest( 65707, 1000629, 2000140, 2653890, Seq2 )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() == Seq2 && actorId == CollectionPoint )
    {
      eventMgr().eventActionStart( player, getId(), EventActionSearch,
        [ this ]( Entity::Player& player, uint32_t eventId, uint64_t additional )
        {
          eventMgr().playQuestScene( player, eventId, 98, NONE, bindSceneReturn( &SubFst028::onGather ) );
        }, nullptr, 0 );
    }
    else if( quest.getSeq() == SeqFinish && actorId == Guithrit )
      eventMgr().playQuestScene( player, getId(), 3, HIDE_HOTBAR, bindSceneReturn( &SubFst028::onTrade ) );
    else
      SearchAmbushQuest::onTalk( quest, player, actorId );
  }

private:
  static constexpr uint32_t CollectionPoint = 2000142;
  static constexpr uint32_t Guithrit = 1000612;

  void onGather( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() != Seq2 || result.errorCode != Common::EVENT_SCENE_SUCCESS )
      return;

    quest.setUI8BH( 1 );
    quest.setSeq( SeqFinish );
  }

  void onTrade( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() != SeqFinish || result.errorCode != Common::EVENT_SCENE_SUCCESS )
      return;

    if( result.numOfResults && result.getResult( 0 ) == 1 )
      eventMgr().playQuestScene( player, getId(), 96, HIDE_HOTBAR, bindSceneReturn( &SubFst028::onReward ) );
    else
      eventMgr().playQuestScene( player, getId(), 95, NONE );
  }
};

EXPOSE_SCRIPT( SubFst028 );
