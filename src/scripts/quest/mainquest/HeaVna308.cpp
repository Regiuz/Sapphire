#include "quest/QuestRoute.h"

using namespace Sapphire;

// Where the Chocobos Roam
class HeaVna308 : public ScriptAPI::QuestRoute
{
public:
  HeaVna308() : QuestRoute( 67145 )
  {
    step( 0, Trigger::Talk, 1012609, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Territory, 398, { dialogue( 4, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 2, Trigger::Talk, 1012612, { dialogue( 5 ) } );
    step( SeqFinish, Trigger::Talk, 1011916, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna308 );
