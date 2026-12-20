#include "quest/QuestRoute.h"

using namespace Sapphire;

// Who Moved My Headcheese
class GaiUsb202 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb202() : QuestRoute( 66369 )
  {
    step( 0, Trigger::Talk, 1006269, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2002050, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002050 ).count( Counter::AL, 5, 1 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2002291, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002291 ).count( Counter::AL, 5, 2 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2002292, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002292 ).count( Counter::AL, 5, 3 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2002293, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002293 ).count( Counter::AL, 5, 4 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2002294, { dialogue( 10, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002294 ).count( Counter::AL, 5, 5 ).spend( Counter::BH );
    step( 2, Trigger::Talk, 2002051, { dialogue( 13 ) } ).interact( 11 ).ambush( 1, { 4293253, 4293254 } );
    step( SeqFinish, Trigger::Talk, 1006269, { rewards( 24 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb202 );
