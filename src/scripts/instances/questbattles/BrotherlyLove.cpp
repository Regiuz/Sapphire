#include <Actor/Player.h>
#include <ScriptObject.h>
#include <Territory/QuestBattle.h>

using namespace Sapphire;

class BrotherlyLove : public ScriptAPI::QuestBattleScript
{
public:
  BrotherlyLove() : QuestBattleScript( 57 )
  {
  }

  void onInit( QuestBattle& instance ) override
  {
    instance.setTimeline( "questbattles/BrotherlyLove", 0 );
  }

  void onPlayerSetup( QuestBattle& instance, Entity::Player& player ) override
  {
    player.setPos( { -295.904f, 13.955f, -58.939f } );
  }

  void onDutyComplete( QuestBattle& instance, Entity::Player& player ) override
  {
    auto pQuest = player.getQuest( instance.getQuestId() );
    if( !pQuest || pQuest->getSeq() != 3 )
      return;

    pQuest->setUI8AL( 0 );
    pQuest->setSeq( 255 );
    player.updateQuest( *pQuest );
  }
};

EXPOSE_SCRIPT( BrotherlyLove );
