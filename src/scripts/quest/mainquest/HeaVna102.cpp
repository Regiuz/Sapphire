#include "quest/QuestRoute.h"

using namespace Sapphire;

// Taking in the Sights
class HeaVna102 : public ScriptAPI::QuestRoute
{
public:
  HeaVna102() : QuestRoute( 67117 )
  {
    step( 0, Trigger::Talk, 1013036, { prompt( 0 ), dialogue( 1, HIDE_HOTBAR | CONDITION_CUTSCENE ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1012316, { dialogue( 7 ) } );
    step( 2, Trigger::Talk, 1012317, { dialogue( 13 ) } );
    step( 3, Trigger::Talk, 1012180, { dialogue( 19 ) } );
    step( SeqFinish, Trigger::Talk, 1012323, { rewards( 26 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna102 );
