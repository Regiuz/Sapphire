#include "quest/QuestRoute.h"

using namespace Sapphire;

// Divine Intervention
class HeaVna118 : public ScriptAPI::QuestRoute
{
public:
  HeaVna118() : QuestRoute( 67133 )
  {
    step( 0, Trigger::Talk, 1012377, { prompt( 0 ), dialogue( 1 ), dialogue( 2, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 1, Trigger::Talk, 1012378, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1012380, { dialogue( 5 ) } );
    step( 3, Trigger::Talk, 1012381, { prompt( 10 ) } ).challenge( 105 );
    step( SeqFinish, Trigger::Talk, 1012381, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna118 );
