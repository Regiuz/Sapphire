#include "../FieldQuest.h"

using namespace Sapphire;

// Don't Shut Me Out
class GaiUsb713 : public ScriptAPI::FieldQuest
{
public:
  GaiUsb713() : FieldQuest( 66444, 1006406, 1006406, 4 )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() == Seq1 && actorId == Blockade )
      eventMgr().playQuestScene( player, getId(), 2, NONE );
    else
      FieldQuest::onTalk( quest, player, actorId );
  }

  void onEventItem( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( quest.getSeq() == Seq1 && actorId == Blockade )
      eventMgr().playQuestScene( player, getId(), 3, NONE, bindSceneReturn( &GaiUsb713::onDemolish ) );
  }

private:
  static constexpr uint32_t Blockade = 2002134;

  void accept( World::Quest& quest ) override
  {
    quest.setUI8BH( 1 );
    quest.setSeq( Seq1 );
  }

  void onDemolish( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() != Seq1 || result.errorCode != Common::EVENT_SCENE_SUCCESS )
      return;

    quest.setUI8BH( 0 );
    quest.setSeq( SeqFinish );
    for( auto layout : { 4293085, 4293087, 4293088 } )
      spawnEnemy( player, layout );
  }
};

EXPOSE_SCRIPT( GaiUsb713 );
