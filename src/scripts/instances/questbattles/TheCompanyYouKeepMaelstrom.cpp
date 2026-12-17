#include <Actor/Player.h>
#include <ScriptObject.h>
#include <Territory/QuestBattle.h>

using namespace Sapphire;

class TheCompanyYouKeepMaelstrom : public ScriptAPI::QuestBattleScript
{
public:
  TheCompanyYouKeepMaelstrom() : QuestBattleScript( 48 )
  {
  }

  void onInit( QuestBattle& instance ) override
  {
    instance.setTimeline( "questbattles/TheCompanyYouKeepMaelstrom", 0 );
  }

  void onPlayerSetup( QuestBattle& instance, Entity::Player& player ) override
  {
    player.setPos( { 366.071f, 77.883f, -345.189f } );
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

EXPOSE_SCRIPT( TheCompanyYouKeepMaelstrom );
