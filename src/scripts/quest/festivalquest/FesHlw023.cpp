#include "quest/QuestRoute.h"

using namespace Sapphire;

// I Burn for You
class FesHlw023 : public ScriptAPI::QuestRoute
{
public:
  FesHlw023() : QuestRoute( 66709 )
  {
    step( 0, Trigger::Talk, 1005487, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1005486, { dialogue( 3 ) } ).give( Counter::BL, 1 );
    step( 2, Trigger::UseItem, 2002769, { dialogue( 5 ) } ).count( Counter::AL, 2, 1 );
    step( 2, Trigger::UseItem, 2002770, { dialogue( 8 ) } ).count( Counter::AL, 2, 2 );
    step( 2, Trigger::UseItem, 2002771, { dialogue( 11 ) } ).count( Counter::BH, 3, 3 );
    step( 2, Trigger::UseItem, 2002772, { dialogue( 14 ) } ).count( Counter::BH, 3, 4 );
    step( 2, Trigger::UseItem, 2002773, { dialogue( 17 ) } ).count( Counter::BH, 3, 5 );
    step( SeqFinish, Trigger::Talk, 1005487, { rewards( 21 ) } );
  }
};

EXPOSE_SCRIPT( FesHlw023 );
