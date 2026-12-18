#include "quest/QuestRoute.h"

using namespace Sapphire;

// Monstrous Mummery
class FesHlw014 : public ScriptAPI::QuestRoute
{
public:
  FesHlw014() : QuestRoute( 66706 )
  {
    step( 0, Trigger::Talk, 1005472, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 1005471, { dialogue( 3 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::UseItem, 2002756, { dialogue( 5 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::UseItem, 2002757, { dialogue( 7 ) } );
    step( 4, Trigger::Talk, 1005476, { dialogue( 9 ) } );
    step( 5, Trigger::Talk, 1005477, { dialogue( 10 ) } ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 1000972, { dialogue( 14 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::UseItem, 1005472, { rewards( 21 ) } );
  }
};

EXPOSE_SCRIPT( FesHlw014 );
