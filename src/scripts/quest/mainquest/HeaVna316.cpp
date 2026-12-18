#include "quest/QuestRoute.h"

using namespace Sapphire;

// Mourn in Passing
class HeaVna316 : public ScriptAPI::QuestRoute
{
public:
  HeaVna316() : QuestRoute( 67153 )
  {
    step( 0, Trigger::Talk, 1013584, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012657, { dialogue( 4 ) } );
    step( 2, Trigger::Talk, 2005448, { dialogue( 9, HIDE_HOTBAR | CONDITION_CUTSCENE ) } ).interact( 12 );
    awaitDuty( 3 );
    step( 4, Trigger::Territory, 400, { dialogue( 15, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1012661, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna316 );
