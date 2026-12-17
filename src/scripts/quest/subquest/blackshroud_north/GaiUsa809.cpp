#include "../FieldQuest.h"

using namespace Sapphire;

// Trouble on the Road
class GaiUsa809 : public ScriptAPI::FieldQuest
{
public:
  GaiUsa809() : FieldQuest( 66329, 1002804, 1002804, 8 )
  {
  }

  void onWithinRange( World::Quest& quest, Entity::Player& player, uint32_t eventId, uint32_t param1,
                      float x, float y, float z ) override
  {
    if( quest.getSeq() == Seq1 && param1 == AmbushRange )
      eventMgr().playQuestScene( player, getId(), 2, NONE, bindSceneReturn( &GaiUsa809::onAmbush ) );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
  {
    if( quest.getSeq() == Seq1 && bnpc.getLayoutId() == Attacker && bnpc.getTriggerOwnerId() == player.getId() )
      quest.setSeq( Seq2 );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( actorId != Adventurer )
      return FieldQuest::onTalk( quest, player, actorId );

    if( quest.getSeq() == Seq1 )
      eventMgr().playQuestScene( player, getId(), 3, NONE );
    else if( quest.getSeq() == Seq2 )
      eventMgr().playQuestScene( player, getId(), 6, HIDE_HOTBAR, bindSceneReturn( &GaiUsa809::onRescue ) );
    else if( quest.getSeq() == SeqFinish )
      eventMgr().playQuestScene( player, getId(), 9, NONE );
  }

private:
  static constexpr uint32_t AmbushRange = 4286922;
  static constexpr uint32_t Attacker = 4286954;
  static constexpr uint32_t Adventurer = 1006249;

  void onAmbush( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq1 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
      spawnEnemy( player, Attacker );
  }

  void onRescue( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq2 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
      quest.setSeq( SeqFinish );
  }
};

EXPOSE_SCRIPT( GaiUsa809 );
