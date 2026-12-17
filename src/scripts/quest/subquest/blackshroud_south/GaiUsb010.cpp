#include "../GuardedObjective.h"

using namespace Sapphire;

// We'll Always Have Ul'dah
class GaiUsb010 : public ScriptAPI::GuardedObjective
{
public:
  GaiUsb010() : GuardedObjective( 66353, 1006283, 1006283, 10, TurnIn::Trade )
  {
  }

  void onWithinRange( World::Quest& quest, Entity::Player& player, uint32_t eventId, uint32_t range,
                      float x, float y, float z ) override
  {
    if( quest.getSeq() == Seq1 && range == 4292885 && quest.getUI8AL() < guards.size() )
      eventMgr().playQuestScene( player, getId(), 2, NONE, bindSceneReturn( &GaiUsb010::onAmbush ) );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( actorId != 1006284 )
      return FieldQuest::onTalk( quest, player, actorId );

    if( quest.getSeq() == SeqFinish )
      eventMgr().playQuestScene( player, getId(), 11, NONE );
    else if( quest.getSeq() == Seq1 && quest.getUI8AL() < guards.size() )
      eventMgr().playQuestScene( player, getId(), 3, NONE, bindSceneReturn( &GaiUsb010::onAmbush ) );
    else if( quest.getSeq() == Seq1 )
      search( player, 35, 4, bindSceneReturn( &GaiUsb010::onRescue ) );
  }

  void onBNpcKill( World::Quest& quest, Entity::BNpc& bnpc, Entity::Player& player ) override
  {
    if( quest.getSeq() == Seq1 && credit( quest, player, bnpc, guards ) )
      quest.setUI8AL( quest.getUI8AL() + 1 );
  }

private:
  static constexpr std::array< uint32_t, 2 > guards{ 4292844, 4292847 };

  void onAmbush( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq1 && result.errorCode == Common::EVENT_SCENE_SUCCESS )
      summon( quest, player, guards );
  }

  void onRescue( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() != Seq1 || result.errorCode != Common::EVENT_SCENE_SUCCESS || quest.getUI8AL() != guards.size() )
      return;

    quest.setBitFlag8( 1, true );
    quest.setUI8BH( 1 );
    quest.setSeq( SeqFinish );
  }
};

EXPOSE_SCRIPT( GaiUsb010 );
