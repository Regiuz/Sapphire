#include "quest/QuestRoute.h"

using namespace Sapphire;

// In Search of Raubahn
class HeaVna202 : public ScriptAPI::QuestRoute
{
public:
  HeaVna202() : QuestRoute( 67136 )
  {
    step( 0, Trigger::Talk, 1013018, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013020, { dialogue( 3 ) } );
    step( SeqFinish, Trigger::Talk, 1013028, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna202 );
