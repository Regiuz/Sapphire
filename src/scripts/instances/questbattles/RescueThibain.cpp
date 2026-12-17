#include <Actor/Player.h>
#include <ScriptObject.h>
#include <Territory/QuestBattle.h>

using namespace Sapphire;

class RescueThibain : public ScriptAPI::QuestBattleScript
{
public:
  RescueThibain() : QuestBattleScript( 9 )
  {
  }

  void onInit( QuestBattle& instance ) override
  {
    instance.setTimeline( "questbattles/RescueThibain", 0 );
  }

  void onPlayerSetup( QuestBattle& instance, Entity::Player& player ) override
  {
    player.setPos( { -393.922f, 60.946f, -156.446f } );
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

EXPOSE_SCRIPT( RescueThibain );
