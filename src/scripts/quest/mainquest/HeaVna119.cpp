#include "quest/QuestRoute.h"

using namespace Sapphire;

// Disclosure
class HeaVna119 : public ScriptAPI::QuestRoute
{
public:
  HeaVna119() : QuestRoute( 67134 )
  {
    step( 0, Trigger::Talk, 1012381, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013033, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1012386, { dialogue( 8, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1012387, { rewards( 14, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
  }
};

EXPOSE_SCRIPT( HeaVna119 );
