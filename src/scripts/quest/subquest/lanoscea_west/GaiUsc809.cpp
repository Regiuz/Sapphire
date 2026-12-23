#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sea Wasp Run
class GaiUsc809 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc809() : QuestRoute( 66569 )
  {
    step( 0, Trigger::Talk, 1006626, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 312 ).when( 360 ).count( Counter::AL, 8 ).collect( Counter::BH ).give( Counter::BH, 8 );
    step( SeqFinish, Trigger::Talk, 1006626, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc809 );
