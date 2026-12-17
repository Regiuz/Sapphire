#include <Actor/Player.h>
#include <ScriptObject.h>
#include <Territory/QuestBattle.h>

using namespace Sapphire;

class LancersTrial : public ScriptAPI::QuestBattleScript
{
public:
  LancersTrial() : QuestBattleScript( 8 )
  {
  }

  void onInit( QuestBattle& instance ) override
  {
    instance.setTimeline( "questbattles/LancersTrial", 0 );
  }

  void onPlayerSetup( QuestBattle& instance, Entity::Player& player ) override
  {
    player.setPos( { 163.460f, 15.900f, -272.036f } );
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

EXPOSE_SCRIPT( LancersTrial );
