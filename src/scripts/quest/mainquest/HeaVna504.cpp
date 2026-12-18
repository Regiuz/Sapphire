#include "quest/QuestRoute.h"

using namespace Sapphire;

// Devourer of Worlds
class HeaVna504 : public ScriptAPI::QuestRoute
{
public:
  HeaVna504() : QuestRoute( 67181 )
  {
    step( 0, Trigger::Talk, 1013089, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013093, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1013090, { dialogue( 6, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1013095, { rewards( 10, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
  }
};

EXPOSE_SCRIPT( HeaVna504 );
