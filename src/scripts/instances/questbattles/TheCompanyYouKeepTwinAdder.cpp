#include <Actor/Player.h>
#include <ScriptObject.h>
#include <Territory/QuestBattle.h>

using namespace Sapphire;

class TheCompanyYouKeepTwinAdder : public ScriptAPI::QuestBattleScript
{
public:
  TheCompanyYouKeepTwinAdder() : QuestBattleScript( 46 )
  {
  }

  void onInit( QuestBattle& instance ) override
  {
    instance.setTimeline( "questbattles/TheCompanyYouKeepTwinAdder", 0 );
  }

  void onPlayerSetup( QuestBattle& instance, Entity::Player& player ) override
  {
    player.setPos( { 58.283f, 7.553f, 466.972f } );
  }

  void onDutyComplete( QuestBattle& instance, Entity::Player& player ) override
  {
    auto pQuest = player.getQuest( instance.getQuestId() );
    if( !pQuest || pQuest->getSeq() != 2 )
      return;

    pQuest->setUI8AL( 0 );
    pQuest->setSeq( 255 );
    player.updateQuest( *pQuest );
  }
};

EXPOSE_SCRIPT( TheCompanyYouKeepTwinAdder );
