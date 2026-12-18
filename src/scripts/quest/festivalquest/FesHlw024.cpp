#include "quest/QuestRoute.h"

using namespace Sapphire;

// Monstrous Mummery
class FesHlw024 : public ScriptAPI::QuestRoute
{
public:
  FesHlw024() : QuestRoute( 66710 )
  {
    step( 0, Trigger::Talk, 1005487, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 1005486, { dialogue( 3 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::UseItem, 2002774, { dialogue( 5 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::UseItem, 2002775, { dialogue( 7 ) } );
    step( 4, Trigger::Talk, 1005491, { dialogue( 9 ) } );
    step( 5, Trigger::Talk, 1005492, { dialogue( 10 ) } ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 1001353, { dialogue( 14 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::UseItem, 1005487, { rewards( 21 ) } );
  }
};

EXPOSE_SCRIPT( FesHlw024 );
