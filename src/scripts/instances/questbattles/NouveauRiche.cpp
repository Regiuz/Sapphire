#include <Actor/Player.h>
#include <ScriptObject.h>
#include <Territory/QuestBattle.h>

using namespace Sapphire;

class NouveauRiche : public ScriptAPI::QuestBattleScript
{
public:
  NouveauRiche() : QuestBattleScript( 13 )
  {
  }

  void onInit( QuestBattle& instance ) override
  {
    instance.setTimeline( "questbattles/NouveauRiche", 0 );
  }

  void onPlayerSetup( QuestBattle& instance, Entity::Player& player ) override
  {
    player.setPos( { 34.482f, 9.396f, -2.789f } );
  }

  void onDutyComplete( QuestBattle& instance, Entity::Player& player ) override
  {
    auto pQuest = player.getQuest( instance.getQuestId() );
    if( !pQuest || pQuest->getSeq() != 6 )
      return;

    pQuest->setUI8AL( 0 );
    pQuest->setSeq( 255 );
    player.updateQuest( *pQuest );
  }
};

EXPOSE_SCRIPT( NouveauRiche );
