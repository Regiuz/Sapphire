#include "quest/QuestRoute.h"

using namespace Sapphire;

// Plowshares to Swords
class SubSea056 : public ScriptAPI::QuestRoute
{
public:
  SubSea056() : QuestRoute( 66004 )
  {
    step( 0, Trigger::Talk, 1002631, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 348 ).count( Counter::AL, 3 ).give( Counter::BH, 1 );
    step( 1, Trigger::Kill, 349 ).count( Counter::AL, 3 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1002631, { prompt( 1 ), dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1002626, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( SubSea056 );
