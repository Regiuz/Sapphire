#include "quest/QuestRoute.h"

using namespace Sapphire;

// U! Ow! That Stings
class GaiUsc711 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc711() : QuestRoute( 66559 )
  {
    step( 0, Trigger::Talk, 1004917, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 1006606, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 1006606, { dialogue( 3 ) } ).count( Counter::AL, 3, 1 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 1006607, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 1006607, { dialogue( 5 ) } ).count( Counter::AL, 3, 2 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 1006608, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 1006608, { dialogue( 7 ) } ).count( Counter::AL, 3, 3 ).spend( Counter::BH );
    step( SeqFinish, Trigger::Talk, 1004917, { rewards( 13 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc711 );
