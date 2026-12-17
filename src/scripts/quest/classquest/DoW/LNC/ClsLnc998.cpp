#include <Actor/Player.h>
#include <Manager/EventMgr.h>
#include <ScriptObject.h>

using namespace Sapphire;

// Way of the Lancer (additional class)
class ClsLnc998 : public ScriptAPI::QuestScript
{
public:
  ClsLnc998() : QuestScript( 65668 )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( actorId == Jillian && quest.getSeq() == Seq0 )
      eventMgr().playQuestScene( player, getId(), 0, NONE, bindSceneReturn( &ClsLnc998::onOffer ) );
    else if( actorId == Ywain && quest.getSeq() == SeqFinish )
      eventMgr().playQuestScene( player, getId(), 1, FADE_OUT | HIDE_UI | DISABLE_SKIP, bindSceneReturn( &ClsLnc998::onReward ) );
  }

private:
  enum Sequence : uint8_t
  {
    Seq0 = 0,
    SeqFinish = 255,
  };

  static constexpr auto Jillian = 1000251;
  static constexpr auto Ywain = 1000254;

  void onOffer( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() == Seq0 && result.errorCode == Common::EVENT_SCENE_SUCCESS && result.getResult( 0 ) == 1 )
      quest.setSeq( SeqFinish );
  }

  void onReward( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    if( quest.getSeq() != SeqFinish || result.errorCode != Common::EVENT_SCENE_SUCCESS || result.getResult( 0 ) != 1 )
      return;

    player.finishQuest( getId() );
    if( !player.isClassJobUnlocked( Common::ClassJob::Lancer ) )
    {
      player.setLevelForClass( 1, Common::ClassJob::Lancer );
      player.addGearSet();
    }
  }
};

EXPOSE_SCRIPT( ClsLnc998 );
