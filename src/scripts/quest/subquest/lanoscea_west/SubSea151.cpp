#include "quest/QuestRoute.h"

using namespace Sapphire;

// Keep Your Day Job
class SubSea151 : public ScriptAPI::QuestRoute
{
public:
  SubSea151() : QuestRoute( 66678 )
  {
    step( 0, Trigger::Talk, 1003359, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 341 ).when( 402 ).count( Counter::AL, 5 );
    step( SeqFinish, Trigger::Talk, 1003359, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubSea151 );
