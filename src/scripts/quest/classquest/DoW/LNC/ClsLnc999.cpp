#include <Actor/Player.h>
#include <Manager/EventMgr.h>
#include <ScriptObject.h>

using namespace Sapphire;

// So You Want to Be a Lancer
class ClsLnc999 : public ScriptAPI::QuestScript
{
public:
  ClsLnc999() : QuestScript( 65716 )
  {
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t actorId ) override
  {
    if( actorId == Jillian && quest.getSeq() == 0 && !player.isClassJobUnlocked( Common::ClassJob::Lancer ) )
      eventMgr().playQuestScene( player, getId(), 0, HIDE_HOTBAR, bindSceneReturn( &ClsLnc999::onOffer ) );
  }

private:
  static constexpr auto Jillian = 1000251;

  void onOffer( World::Quest& quest, Entity::Player& player, const Event::SceneResult& result )
  {
    // The scene returns the player's answer even when Jillian explains the class change requirement.
    if( result.errorCode == Common::EVENT_SCENE_SUCCESS && result.getResult( 0 ) == 1 && player.hasReward( Common::UnlockEntry::GearSets ) )
      player.finishQuest( getId() );
  }
};

EXPOSE_SCRIPT( ClsLnc999 );
