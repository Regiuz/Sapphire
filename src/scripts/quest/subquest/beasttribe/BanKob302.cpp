#include "quest/QuestRoute.h"

using namespace Sapphire;

// Friends in Low Places
class BanKob302 : public ScriptAPI::QuestRoute
{
public:
  BanKob302() : QuestRoute( 66901 )
  {
    step( 0, Trigger::Talk, 1005930, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 755 ).when( 2518 ).count( Counter::AL, 5 );
    step( 1, Trigger::Kill, 756 ).when( 2519 ).count( Counter::AL, 5 );
    step( 1, Trigger::Kill, 757 ).when( 2521 ).count( Counter::AL, 5 );
    step( 1, Trigger::Kill, 758 ).when( 2520 ).count( Counter::AL, 5 );
    step( SeqFinish, Trigger::Talk, 1005930, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( BanKob302 );
