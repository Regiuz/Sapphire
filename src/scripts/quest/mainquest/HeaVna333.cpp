#include "quest/QuestRoute.h"

using namespace Sapphire;

// Into the Aery
class HeaVna333 : public ScriptAPI::QuestRoute
{
public:
  HeaVna333() : QuestRoute( 67170 )
  {
    step( 0, Trigger::Talk, 1012589, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013168, { dialogue( 3, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    awaitDuty( 2 );
    step( 3, Trigger::Territory, 400, { dialogue( 13, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1012746, { rewards( 14 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna333 );
