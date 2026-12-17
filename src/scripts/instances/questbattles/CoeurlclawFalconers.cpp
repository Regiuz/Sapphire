#include <Actor/Player.h>
#include <ScriptObject.h>
#include <Territory/QuestBattle.h>

using namespace Sapphire;

class CoeurlclawFalconers : public ScriptAPI::QuestBattleScript
{
public:
  CoeurlclawFalconers() : QuestBattleScript( 2 )
  {
  }

  void onInit( QuestBattle& instance ) override
  {
    instance.setTimeline( "questbattles/CoeurlclawFalconers", 0 );
  }

  void onPlayerSetup( QuestBattle& instance, Entity::Player& player ) override
  {
    player.setPos( { 300.280f, 6.768f, -39.455f } );
  }

  void onDutyComplete( QuestBattle& instance, Entity::Player& player ) override
  {
    auto pQuest = player.getQuest( instance.getQuestId() );
    if( !pQuest || pQuest->getSeq() != 1 )
      return;

    pQuest->setUI8AL( 0 );
    pQuest->setSeq( 2 );
    player.updateQuest( *pQuest );
  }
};

EXPOSE_SCRIPT( CoeurlclawFalconers );
