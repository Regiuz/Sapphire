#include "quest/QuestRoute.h"

using namespace Sapphire;

// D Is for Dead
class GaiUsc107 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc107() : QuestRoute( 66494 )
  {
    step( 0, Trigger::Talk, 1006496, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 188 ).when( 275 ).count( Counter::AL, 5 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( SeqFinish, Trigger::Talk, 1006496, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc107 );
