#include "quest/QuestRoute.h"
#include <StatusEffect/StatusEffect.h>

using namespace Sapphire;

// Waterbringer
class BanSyl207 : public ScriptAPI::QuestRoute
{
public:
  BanSyl207() : QuestRoute( 66809 )
  {
    step( 0, Trigger::Talk, 1005562, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005883, { dialogue( 4 ) } );
    step( 2, Trigger::Talk, 2003254 ).count( Counter::AH, 3, 1 ).interact( 2 ).collect( Counter::DL ).give( Counter::CH, 3 );
    step( 2, Trigger::Talk, 2003255 ).count( Counter::AH, 3, 2 ).interact( 2 ).collect( Counter::DL ).give( Counter::CH, 3 );
    step( 2, Trigger::Talk, 2003256 ).count( Counter::AH, 3, 3 ).interact( 2 ).collect( Counter::DL ).give( Counter::CH, 3 );
    step( 2, Trigger::Talk, 2003349 ).count( Counter::AH, 3, 4 ).interact( 2 ).collect( Counter::DL ).give( Counter::CH, 3 );
    step( 2, Trigger::Talk, 2003350 ).count( Counter::AH, 3, 5 ).interact( 2 ).collect( Counter::DL ).give( Counter::CH, 3 );
    step( 2, Trigger::Talk, 2003351 ).count( Counter::AH, 3, 6 ).interact( 2 ).collect( Counter::DL ).give( Counter::CH, 3 );
    step( 3, Trigger::Talk, 2003257, { dialogue( 35, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 2003257 ).count( Counter::AH, 3, 1 ).spend( Counter::CH );
    step( 3, Trigger::Talk, 2003258, { dialogue( 37, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 2003258 ).count( Counter::AH, 3, 2 ).spend( Counter::CH );
    step( 3, Trigger::Talk, 2003259, { dialogue( 39, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 2003259 ).count( Counter::AH, 3, 3 ).spend( Counter::CH );
    step( SeqFinish, Trigger::Talk, 1005562, { rewards( 42 ) } );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t target ) override
  {
    if( quest.getSeq() == 2 )
    {
      if( target == 1005883 )
      {
        applyEffect( player, 416 );
        eventMgr().eventFinish( player, getId(), 0 );
        return;
      }
      if( !player.hasStatusEffect( 416 ) )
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
  }

private:
  static void applyEffect( Entity::Player& player, uint32_t status )
  {
    if( !player.hasStatusEffect( status ) )
      player.addStatusEffect( std::make_shared< StatusEffect::StatusEffect >( status, player.getAsPlayer(),
                                                                            player.getAsPlayer(), 180000, 3000 ) );
  }
};

EXPOSE_SCRIPT( BanSyl207 );
