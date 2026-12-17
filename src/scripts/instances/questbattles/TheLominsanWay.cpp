#include <Actor/Player.h>
#include <ScriptObject.h>
#include <Territory/QuestBattle.h>

using namespace Sapphire;

class TheLominsanWay : public ScriptAPI::QuestBattleScript
{
public:
  TheLominsanWay() : QuestBattleScript( 59 )
  {
  }

  void onInit( QuestBattle& instance ) override
  {
    instance.setTimeline( "questbattles/TheLominsanWay", 0 );
  }

  void onPlayerSetup( QuestBattle& instance, Entity::Player& player ) override
  {
    player.setPos( { 693.974f, 66.178f, -289.845f } );
  }

  void onDutyComplete( QuestBattle& instance, Entity::Player& player ) override
  {
    auto pQuest = player.getQuest( instance.getQuestId() );
    if( !pQuest || pQuest->getSeq() != 1 )
      return;

    pQuest->setUI8AL( 0 );
    pQuest->setSeq( 255 );
    player.updateQuest( *pQuest );
  }
};

EXPOSE_SCRIPT( TheLominsanWay );
