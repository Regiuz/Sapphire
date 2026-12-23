#include "quest/QuestRoute.h"

using namespace Sapphire;

// Problem with Plasma
class GaiUsc412 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc412() : QuestRoute( 66523 )
  {
    step( 0, Trigger::Talk, 1006542, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 46 ).count( Counter::AL, 3 ).collect( Counter::BH ).give( Counter::CH, 3 );
    step( 2, Trigger::Talk, 2002203, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002203, { dialogue( 3 ) } ).count( Counter::AH, 3, 1 ).spend( Counter::CH );
    step( 2, Trigger::Talk, 2002204, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002204, { dialogue( 5 ) } ).count( Counter::AH, 3, 2 ).spend( Counter::CH );
    step( 2, Trigger::Talk, 2002205, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002205, { dialogue( 7 ) } ).count( Counter::AH, 3, 3 ).spend( Counter::CH );
    step( 3, Trigger::Talk, 2002451, { dialogue( 9 ) } ).interact( 1 ).ambush( 1, { 4302030 } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006542, { prompt( 10 ), rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc412 );
