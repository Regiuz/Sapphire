#include "quest/QuestRoute.h"

using namespace Sapphire;

// In Search of Iceheart
class HeaVna303 : public ScriptAPI::QuestRoute
{
public:
  HeaVna303() : QuestRoute( 67140 )
  {
    step( 0, Trigger::Talk, 1012588, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Territory, 433, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1013422, { dialogue( 5 ) } );
    step( 3, Trigger::Talk, 1011231, { dialogue( 8 ) } );
    step( 4, Trigger::Talk, 1012592, { dialogue( 9 ) } );
    step( 5, Trigger::Range, 5853266 ).ambush( 1, { 5887477, 5887478 } );
    step( SeqFinish, Trigger::Talk, 1012592, { rewards( 21 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna303 );
