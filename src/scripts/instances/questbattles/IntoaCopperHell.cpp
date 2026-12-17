#include <ScriptObject.h>
#include <Actor/Player.h>
#include <Territory/QuestBattle.h>

using namespace Sapphire;

class IntoaCopperHell : public ScriptAPI::QuestBattleScript
{
public:
  IntoaCopperHell() : QuestBattleScript( 44 )
  {
  }

  void onInit( QuestBattle& instance ) override
  {
    instance.setTimeline( "questbattles/IntoaCopperHell" );
  }

  void onPlayerSetup( QuestBattle& instance, Entity::Player& player ) override
  {
    player.setPos( { 39.f, 4.f, -143.f } );
    player.setRot( 3.14f );
  }

  void onDutyComplete( QuestBattle& instance, Entity::Player& player ) override
  {
    const auto index = player.getQuestIndex( instance.getQuestId() );
    if( index < 0 )
      return;

    auto& quest = player.getQuestByIndex( index );
    if( quest.getSeq() != 4 )
      return;

    quest.setSeq( 5 );
  }
};

EXPOSE_SCRIPT( IntoaCopperHell );
