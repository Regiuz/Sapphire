#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Beacon That Burns You
class BanAma310 : public ScriptAPI::QuestRoute
{
public:
  BanAma310() : QuestRoute( 66787 )
  {
    step( 0, Trigger::Talk, 1005552, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 2453 ).when( 1878 ).count( Counter::AL, 2 );
    step( SeqFinish, Trigger::Talk, 1005552, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( BanAma310 );
