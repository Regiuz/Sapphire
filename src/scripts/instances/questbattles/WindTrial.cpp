#include <Actor/Player.h>
#include <ScriptObject.h>
#include <Territory/QuestBattle.h>

using namespace Sapphire;

class WindTrial : public ScriptAPI::QuestBattleScript
{
public:
  WindTrial() : QuestBattleScript( 54 )
  {
  }

  void onInit( QuestBattle& instance ) override
  {
    instance.setTimeline( "questbattles/WindTrial", 0 );
  }

  void onPlayerSetup( QuestBattle& instance, Entity::Player& player ) override
  {
    player.setPos( { -514.178f, 6.000f, 27.721f } );
  }

  void onDutyComplete( QuestBattle& instance, Entity::Player& player ) override
  {
    auto pQuest = player.getQuest( instance.getQuestId() );
    if( !pQuest || pQuest->getSeq() != 4 )
      return;

    pQuest->setUI8AL( 0 );
    pQuest->setSeq( 5 );
    player.updateQuest( *pQuest );
  }
};

EXPOSE_SCRIPT( WindTrial );
