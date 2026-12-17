#include <ScriptObject.h>
#include <Actor/Player.h>
#include <Territory/QuestBattle.h>

using namespace Sapphire;

class LordoftheInferno : public ScriptAPI::QuestBattleScript
{
public:
  LordoftheInferno() : QuestBattleScript( 45 )
  {
  }

  void onInit( QuestBattle& instance ) override
  {
    instance.setTimeline( "questbattles/LordoftheInferno" );
  }

  void onPlayerSetup( QuestBattle& instance, Entity::Player& player ) override
  {
    player.setPos( { -333.f, -11.4f, -239.f } );
    player.setRot( 2.36f );
  }

  void onDutyComplete( QuestBattle& instance, Entity::Player& player ) override
  {
    const auto index = player.getQuestIndex( instance.getQuestId() );
    if( index < 0 )
      return;

    auto& quest = player.getQuestByIndex( index );
    if( quest.getSeq() != 2 )
      return;

    // The captives are moved to Zanr'ak after the ambush.
    player.setInstanceReturn( 4165046 );
    quest.setSeq( 3 );
  }
};

EXPOSE_SCRIPT( LordoftheInferno );
