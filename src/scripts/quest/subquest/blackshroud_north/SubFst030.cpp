#include "../FieldQuest.h"

using namespace Sapphire;

// The Nose Knows
class SubFst030 : public ScriptAPI::FieldQuest
{
public:
  SubFst030() : FieldQuest( 65709, 1000632, 1000632, 4 )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() == Seq0 && actorId == 1000632 )
      eventMgr().playQuestScene( player, getId(), 0, HIDE_HOTBAR, bindSceneReturn( &SubFst030::onStart ) );
    else if( quest.getSeq() == Seq1 && actorId == 1000784 )
      eventMgr().playQuestScene( player, getId(), 1, HIDE_HOTBAR, bindSceneReturn( &SubFst030::onBriefing ) );
    else if( quest.getSeq() == Seq2 && actorId == 2000146 )
    {
      eventMgr().eventActionStart( player, getId(), 6,
        [ this ]( Entity::Player& player, uint32_t eventId, uint64_t additional )
        {
          eventMgr().playQuestScene( player, eventId, 100, NONE, bindSceneReturn( &SubFst030::onGather ) );
        }, nullptr, 0 );
    }
    else if( quest.getSeq() == Seq3 && actorId == 1000764 )
      eventMgr().playQuestScene( player, getId(), 3, HIDE_HOTBAR, bindSceneReturn( &SubFst030::onTrade ) );
    else if( quest.getSeq() == SeqFinish )
      FieldQuest::onTalk( quest, player, actorId );
  }

private:
  static constexpr uint8_t Seq3 = 3;

  void onStart( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq0 && confirmed( result ) )
      quest.setSeq( Seq1 );
  }

  void onBriefing( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq1 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
      quest.setSeq( Seq2 );
  }

  void onGather( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq2 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
    {
      quest.setUI8BH( 1 );
      quest.setSeq( Seq3 );
    }
  }

  void onTrade( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() != Seq3 || result.errorCode != Common::EVENT_SCENE_SUCCESS )
      return;

    if( confirmed( result ) )
    {
      quest.setUI8BH( 0 );
      quest.setSeq( SeqFinish );
      eventMgr().playQuestScene( player, getId(), 98, NONE );
    }
    else
      eventMgr().playQuestScene( player, getId(), 97, NONE );
  }
};

EXPOSE_SCRIPT( SubFst030 );
