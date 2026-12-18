#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Dying Wish
class SubWil115 : public ScriptAPI::QuestRoute
{
public:
  SubWil115() : QuestRoute( 66160 )
  {
    step( 0, Trigger::Talk, 1003931, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 194 ).count( Counter::AL, 5 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1004575, { prompt( 1 ), dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1003931, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( SubWil115 );
