#include "quest/QuestRoute.h"
#include <StatusEffect/StatusEffect.h>

using namespace Sapphire;

// Feathers and Folly
class BanSyl005 : public ScriptAPI::QuestRoute
{
public:
  BanSyl005() : QuestRoute( 66792 )
  {
    step( 0, Trigger::Talk, 1005564, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005577, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1008361, { dialogue( 5 ) } );
    step( 3, Trigger::Talk, 2003388 ).interact( 1 ).ambush( 1, { 4549562 } );
    step( 4, Trigger::Talk, 1005616, { dialogue( 10, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 5, Trigger::Talk, 1005575, { dialogue( 21 ) } ).interact( 35 ).ambush( 1, { 4499133, 4499134, 4499135 } ).guardedBy( 4577358 );
    step( 6, Trigger::Talk, 2002883 ).interact( 3 );
    step( 7, Trigger::Talk, 2003423 ).interact( 1 );
    step( 8, Trigger::Talk, 1005564, { dialogue( 39, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1000168, { rewards( 44 ) } );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t target ) override
  {
    if( quest.getSeq() == 7 )
    {
      if( target == 2002883 )
      {
        applyEffect( player, 404 );
        eventMgr().eventFinish( player, getId(), 0 );
        return;
      }
      if( !player.hasStatusEffect( 404 ) )
        return;
    }
    QuestRoute::onTalk( quest, player, target );
  }

  void onSequenceChanged( World::Quest& quest, Entity::Player& player ) override
  {
    if( quest.getSeq() == 7 )
      applyEffect( player, 404 );
    if( quest.getSeq() == 8 )
      player.removeSingleStatusEffectById( 404 );
  }

private:
  static void applyEffect( Entity::Player& player, uint32_t status )
  {
    if( !player.hasStatusEffect( status ) )
      player.addStatusEffect( std::make_shared< StatusEffect::StatusEffect >( status, player.getAsPlayer(),
                                                                            player.getAsPlayer(), 180000, 3000 ) );
  }
};

EXPOSE_SCRIPT( BanSyl005 );
