#include "quest/QuestRoute.h"

using namespace Sapphire;

// I Burn for You
class FesHlw013 : public ScriptAPI::QuestRoute
{
public:
  FesHlw013() : QuestRoute( 66705 )
  {
    step( 0, Trigger::Talk, 1005472, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1005471, { dialogue( 3 ) } ).give( Counter::BL, 1 );
    step( 2, Trigger::UseItem, 2002751, { dialogue( 5 ) } ).count( Counter::AL, 2, 1 );
    step( 2, Trigger::UseItem, 2002752, { dialogue( 8 ) } ).count( Counter::AL, 2, 2 );
    step( 2, Trigger::UseItem, 2002753, { dialogue( 11 ) } ).count( Counter::BH, 3, 3 );
    step( 2, Trigger::UseItem, 2002754, { dialogue( 14 ) } ).count( Counter::BH, 3, 4 );
    step( 2, Trigger::UseItem, 2002755, { dialogue( 17 ) } ).count( Counter::BH, 3, 5 );
    step( SeqFinish, Trigger::Talk, 1005472, { rewards( 21 ) } );
  }
};

EXPOSE_SCRIPT( FesHlw013 );
