#include "quest/QuestRoute.h"

using namespace Sapphire;

// Star-crossed Rivals
class ClsPgl250 : public ScriptAPI::QuestRoute
{
public:
  ClsPgl250() : QuestRoute( 66102 )
  {
    step( 0, Trigger::Talk, 1003817, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1003827, { dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1003829, { dialogue( 2 ) } ).give( Counter::CL, 4 );
    step( 3, Trigger::UseItem, 2001522, { dialogue( 3 ) } ).count( Counter::AH, 4, 1 ).give( Counter::BH, 1 );
    step( 3, Trigger::UseItem, 2001523, { dialogue( 5 ) } ).count( Counter::AH, 4, 2 ).give( Counter::BH, 1 );
    step( 3, Trigger::UseItem, 2001524, { dialogue( 7 ) } ).count( Counter::AH, 4, 3 ).give( Counter::BH, 1 );
    step( 3, Trigger::UseItem, 2001525, { dialogue( 9 ) } ).count( Counter::AH, 4, 4 ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1003829, { prompt( 12 ) } ).challenge( 32 );
    step( SeqFinish, Trigger::Talk, 1003817, { rewards( 23 ) } );
  }
};

EXPOSE_SCRIPT( ClsPgl250 );
