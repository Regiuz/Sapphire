#include "quest/QuestRoute.h"

using namespace Sapphire;

// No Sea Wasp for You
class GaiUsc810 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc810() : QuestRoute( 66570 )
  {
    step( 0, Trigger::Talk, 1006627, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 312 ).when( 360 ).count( Counter::AL, 8 ).collect( Counter::BH ).give( Counter::BH, 8 );
    step( SeqFinish, Trigger::Talk, 1006627, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc810 );
