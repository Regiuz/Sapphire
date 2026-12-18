#include "quest/QuestRoute.h"

using namespace Sapphire;

// Purple Flame, Purple Flame
class HeaVna307 : public ScriptAPI::QuestRoute
{
public:
  HeaVna307() : QuestRoute( 67144 )
  {
    step( 0, Trigger::Talk, 1012764, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 3988 ).when( 3479 ).count( Counter::AL, 2 );
    step( SeqFinish, Trigger::Talk, 1012670, { prompt( 7 ), dialogue( 8, HIDE_HOTBAR | CONDITION_CUTSCENE ), rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna307 );
