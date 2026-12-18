#include "quest/QuestRoute.h"

using namespace Sapphire;

// Moegramm Had a Little Lamb
class SubSea069 : public ScriptAPI::QuestRoute
{
public:
  SubSea069() : QuestRoute( 66017 )
  {
    step( 0, Trigger::Talk, 1002657, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1002550, { dialogue( 1 ) } ).give( Counter::BH, 3 );
    step( 2, Trigger::UseItem, 1002600, { dialogue( 5 ) } ).count( Counter::AL, 3, 1 ).give( Counter::BH, 3 );
    step( 2, Trigger::UseItem, 1002611, { dialogue( 8 ) } ).count( Counter::AL, 3, 2 ).give( Counter::BH, 3 );
    step( 2, Trigger::UseItem, 1002614, { dialogue( 11 ) } ).count( Counter::AL, 3, 3 ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1002657, { rewards( 14 ) } );
  }
};

EXPOSE_SCRIPT( SubSea069 );
