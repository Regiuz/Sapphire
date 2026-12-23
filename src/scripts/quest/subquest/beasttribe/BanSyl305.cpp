#include "quest/QuestRoute.h"
#include <StatusEffect/StatusEffect.h>

using namespace Sapphire;

// Mist Opportunities
class BanSyl305 : public ScriptAPI::QuestRoute
{
public:
  BanSyl305() : QuestRoute( 66817 )
  {
    step( 0, Trigger::Talk, 1005563, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 2 );
    step( 1, Trigger::Talk, 1005885, { dialogue( 2 ) } ).give( Counter::CL, 2 );
    step( 2, Trigger::Talk, 2003280, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003280 ).count( Counter::AH, 2, 1 ).spend( Counter::CL );
    step( 2, Trigger::Talk, 2003281, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003281 ).count( Counter::AH, 2, 2 ).spend( Counter::CL );
    step( 2, Trigger::Talk, 2003282, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003282 ).count( Counter::AH, 2, 3 ).spend( Counter::CL );
    step( 2, Trigger::Talk, 2003283, { dialogue( 10, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003283 ).count( Counter::AH, 2, 4 ).spend( Counter::CL );
    step( SeqFinish, Trigger::Talk, 1005563, { rewards( 28 ) } );
  }

  void onTalk( World::Quest& quest, Entity::Player& player, uint64_t target ) override
  {
    if( quest.getSeq() == 2 )
    {
      if( target == 1005885 )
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

EXPOSE_SCRIPT( BanSyl305 );
