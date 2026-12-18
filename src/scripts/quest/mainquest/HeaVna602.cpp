#include "quest/QuestRoute.h"

using namespace Sapphire;

// Aetherial Trail
class HeaVna602 : public ScriptAPI::QuestRoute
{
public:
  HeaVna602() : QuestRoute( 67187 )
  {
    step( 0, Trigger::Talk, 1013162, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012389, { dialogue( 3, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 2, Trigger::Talk, 1012391, { dialogue( 6, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1012394, { rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna602 );
