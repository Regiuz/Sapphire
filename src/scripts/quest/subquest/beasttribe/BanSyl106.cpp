#include "quest/QuestRoute.h"
#include <StatusEffect/StatusEffect.h>

using namespace Sapphire;

// Now You See Me
class BanSyl106 : public ScriptAPI::QuestRoute
{
public:
  BanSyl106() : QuestRoute( 66798 )
  {
    step( 0, Trigger::Talk, 1005561, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008329, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2003075 ).interact( 2 ).count( Counter::AH, 2, 1 ).collect( Counter::DL ).give( Counter::BH, 2 );
    step( 2, Trigger::Talk, 2003076 ).interact( 2 ).count( Counter::AH, 2, 2 ).collect( Counter::DL ).give( Counter::BH, 2 );
    step( 2, Trigger::Talk, 2003077 ).interact( 2 ).count( Counter::AH, 2, 3 ).collect( Counter::DL ).give( Counter::BH, 2 );
    step( 2, Trigger::Talk, 2003078 ).interact( 2 ).count( Counter::AH, 2, 4 ).collect( Counter::DL ).give( Counter::BH, 2 );
    step( 2, Trigger::Talk, 2003303 ).interact( 2 ).count( Counter::AH, 2, 5 ).collect( Counter::DL ).give( Counter::BH, 2 );
    step( 2, Trigger::Talk, 2003304 ).interact( 2 ).count( Counter::AH, 2, 6 ).collect( Counter::DL ).give( Counter::BH, 2 );
    step( SeqFinish, Trigger::Talk, 1005561, { prompt( 34 ), rewards( 35 ) } );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t target ) override
  {
    if( quest.getSeq() == 2 )
    {
      if( target == 1008329 )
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
    if( quest.getSeq() == SeqFinish )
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

EXPOSE_SCRIPT( BanSyl106 );
