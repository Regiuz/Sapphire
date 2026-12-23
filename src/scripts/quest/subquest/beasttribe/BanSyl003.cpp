#include "quest/QuestRoute.h"
#include <StatusEffect/StatusEffect.h>

using namespace Sapphire;

// Pilfered Podlings
class BanSyl003 : public ScriptAPI::QuestRoute
{
public:
  BanSyl003() : QuestRoute( 66790 )
  {
    step( 0, Trigger::Talk, 1005565, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005564, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1005571, { dialogue( 12 ) } );
    step( 3, Trigger::Talk, 2002865 ).interact( 3 );
    step( 4, Trigger::Talk, 2003035 ).interact( 1 );
    step( SeqFinish, Trigger::Talk, 1005565, { rewards( 25, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t target ) override
  {
    if( quest.getSeq() == 2 )
    {
      if( target == 1005564 )
      {
        applyEffect( player, 416 );
        eventMgr().eventFinish( player, getId(), 0 );
        return;
      }
      if( !player.hasStatusEffect( 416 ) )
        return;
    }
    if( quest.getSeq() == 4 )
    {
      if( target == 2002865 )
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
    if( quest.getSeq() == 2 )
      applyEffect( player, 416 );
    if( quest.getSeq() == 3 )
      player.removeSingleStatusEffectById( 416 );
    if( quest.getSeq() == 4 )
      applyEffect( player, 404 );
    if( quest.getSeq() == SeqFinish )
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

EXPOSE_SCRIPT( BanSyl003 );
