#include "quest/QuestRoute.h"

using namespace Sapphire;

// Coming to Ishgard
class HeaVna101 : public ScriptAPI::QuestRoute
{
public:
  HeaVna101() : QuestRoute( 67116 )
  {
    step( 0, Trigger::Talk, 1010925, { prompt( 0 ), dialogue( 1, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 1, Trigger::Talk, 1012308, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1012309, { prompt( 5 ) } ).travel( 418, 5851918 );
    step( 3, Trigger::Territory, 418, { dialogue( 8, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 3, Trigger::Talk, 1012309, { prompt( 9 ) } ).travel( 418, 5851918, true );
    step( 4, Trigger::Talk, 1012310, { dialogue( 12 ) } );
    step( SeqFinish, Trigger::Talk, 1012313, { rewards( 15 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna101 );
