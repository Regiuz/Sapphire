#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Spirit Is Willing
class ClsPgl150 : public ScriptAPI::QuestRoute
{
public:
  ClsPgl150() : QuestRoute( 66094 )
  {
    step( 0, Trigger::Talk, 1003817, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 26 ).when( 216 ).count( Counter::AL, 5 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1003822, { prompt( 2 ), dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1001578, { dialogue( 5 ) } ).count( Counter::AL, 3, 1 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1001445, { dialogue( 6 ) } ).count( Counter::AL, 3, 2 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1004148, { dialogue( 7 ) } ).count( Counter::AL, 3, 3 ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1003822, { dialogue( 9 ) } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 2001349, { prompt( 14 ) } ).interact( 11 ).challenge( 30 );
    step( 6, Trigger::Talk, 1004149, { dialogue( 16 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1003827, { rewards( 20 ) } );
  }
};

EXPOSE_SCRIPT( ClsPgl150 );
