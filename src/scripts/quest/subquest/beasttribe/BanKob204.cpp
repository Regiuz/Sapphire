#include "quest/QuestRoute.h"

using namespace Sapphire;

// Too Hot to Handle
class BanKob204 : public ScriptAPI::QuestRoute
{
public:
  BanKob204() : QuestRoute( 66874 )
  {
    step( 0, Trigger::Talk, 1005929, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 2833 ).when( 2528 ).count( Counter::AL, 2 );
    step( SeqFinish, Trigger::Talk, 1005929, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( BanKob204 );
