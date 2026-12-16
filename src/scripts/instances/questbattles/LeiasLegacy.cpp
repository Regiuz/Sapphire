#include <ScriptObject.h>
#include <Actor/Player.h>
#include <Manager/EventMgr.h>
#include <Territory/QuestBattle.h>

using namespace Sapphire;

class LeiasLegacy : public ScriptAPI::QuestBattleScript
{
public:
  LeiasLegacy() : QuestBattleScript( 14 )
  {
  }

  void onInit( QuestBattle& instance ) override
  {
    instance.setTimeline( "questbattles/LeiasLegacy" );
    instance.addEObj( "LeiasEgg", 2000990, 0, 3867263, 4, { -189.5892f, -26.5265f, 295.9839f }, 1.f, 0.f, 0 );
  }

  void onPlayerSetup( QuestBattle& instance, Entity::Player& player ) override
  {
    player.setPos( { -166.5f, -27.4f, 294.0f } );
    player.setRot( -1.6f );
  }

  void onDutyComplete( QuestBattle& instance, Entity::Player& player ) override
  {
    auto& quest = player.getQuestByIndex( player.getQuestIndex( instance.getQuestId() ) );
    if( quest.getSeq() != 3 )
      return;

    eventMgr().sendEventNotice( player, instance.getQuestId(), 2, 0 );
    quest.setSeq( 4 );
  }
};

EXPOSE_SCRIPT( LeiasLegacy );
