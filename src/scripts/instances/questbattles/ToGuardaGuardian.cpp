#include <ScriptObject.h>
#include <Actor/Player.h>
#include <Manager/EventMgr.h>
#include <Territory/QuestBattle.h>

using namespace Sapphire;

class ToGuardaGuardian : public ScriptAPI::QuestBattleScript
{
public:
  ToGuardaGuardian() : QuestBattleScript( 12 )
  {
  }

  void onInit( QuestBattle& instance ) override
  {
    instance.setTimeline( "questbattles/ToGuardaGuardian" );
  }

  void onPlayerSetup( QuestBattle& instance, Entity::Player& player ) override
  {
    player.setPos( { -299.6091f, 21.2f, 161.1517f } );
    player.setRot( -0.63638f );
  }

  void onDutyComplete( QuestBattle& instance, Entity::Player& player ) override
  {
    auto& quest = player.getQuestByIndex( player.getQuestIndex( instance.getQuestId() ) );
    if( quest.getSeq() != 2 )
      return;

    eventMgr().sendEventNotice( player, instance.getQuestId(), 1, 0 );
    quest.setSeq( 3 );
  }
};

EXPOSE_SCRIPT( ToGuardaGuardian );
