#include "quest/QuestRoute.h"

using namespace Sapphire;

// Dark and Stormy Night
class GaiUsb707 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb707() : QuestRoute( 66438 )
  {
    step( 0, Trigger::Talk, 1006402, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2002126, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002126 ).count( Counter::AL, 5, 1 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2002127, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002127 ).count( Counter::AL, 5, 2 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2002128, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002128 ).count( Counter::AL, 5, 3 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2002129, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002129 ).count( Counter::AL, 5, 4 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2002130, { dialogue( 10, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002130 ).count( Counter::AL, 5, 5 ).spend( Counter::BH );
    step( SeqFinish, Trigger::Talk, 1006402, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb707 );
