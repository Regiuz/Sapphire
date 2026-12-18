#include "quest/QuestRoute.h"

using namespace Sapphire;

// Good for What Ales You
class SubSea159 : public ScriptAPI::QuestRoute
{
public:
  SubSea159() : QuestRoute( 66962 )
  {
    step( 0, Trigger::Talk, 1003505, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007960, { dialogue( 2 ) } ).count( Counter::AL, 3, 1 ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1007961, { dialogue( 4 ) } ).count( Counter::AL, 3, 2 ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1007962, { dialogue( 6 ) } ).count( Counter::AL, 3, 3 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1007797, { dialogue( 8 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1003505, { prompt( 17 ), rewards( 18 ) } );
  }
};

EXPOSE_SCRIPT( SubSea159 );
