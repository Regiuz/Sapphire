#include "quest/QuestRoute.h"

using namespace Sapphire;

// Mushroom Madness
class BanSyl203 : public ScriptAPI::QuestRoute
{
public:
  BanSyl203() : QuestRoute( 66805 )
  {
    step( 0, Trigger::Talk, 1005562, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2003242, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003242 ).count( Counter::AL, 4, 1 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2003243, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003243 ).count( Counter::AL, 4, 2 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2003244, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003244 ).count( Counter::AL, 4, 3 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2003245, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003245 ).count( Counter::AL, 4, 4 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2003246, { dialogue( 10, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003246 ).count( Counter::AL, 4, 5 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2003247, { dialogue( 12, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003247 ).count( Counter::AL, 4, 6 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2003248, { dialogue( 14, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003248 ).count( Counter::AL, 4, 7 ).spend( Counter::BH );
    step( SeqFinish, Trigger::Talk, 1005562, { rewards( 17 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl203 );
