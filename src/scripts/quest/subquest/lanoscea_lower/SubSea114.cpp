#include "quest/QuestRoute.h"

using namespace Sapphire;

// Constant Carvings
class SubSea114 : public ScriptAPI::QuestRoute
{
public:
  SubSea114() : QuestRoute( 65947 )
  {
    step( 0, Trigger::Talk, 1002236, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 138 ).when( 399 ).count( Counter::AL, 4 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1002445, { prompt( 2 ), dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1002236, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( SubSea114 );
