#include "quest/QuestRoute.h"

using namespace Sapphire;

// An Ill-conceived Venture
class SubCts813 : public ScriptAPI::QuestRoute
{
public:
  SubCts813() : QuestRoute( 66970 )
  {
    step( 0, Trigger::Talk, 1008798, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008799, { dialogue( 2 ), dialogue( 4 ) } ).ambush( 1, { 4696205, 4696206 } );
    step( SeqFinish, Trigger::Talk, 1001963, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( SubCts813 );
