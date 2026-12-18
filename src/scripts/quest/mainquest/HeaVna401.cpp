#include "quest/QuestRoute.h"

using namespace Sapphire;

// He Who Would Not Be Denied
class HeaVna401 : public ScriptAPI::QuestRoute
{
public:
  HeaVna401() : QuestRoute( 67173 )
  {
    step( 0, Trigger::Talk, 1012750, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Territory, 433, { dialogue( 3, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1012753, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna401 );
