#include "quest/QuestRoute.h"

using namespace Sapphire;

// Over the Wall
class HeaVna104 : public ScriptAPI::QuestRoute
{
public:
  HeaVna104() : QuestRoute( 67119 )
  {
    step( 0, Trigger::Talk, 1012328, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012331, { prompt( 2 ) } ).travel( 397, 5856605 );
    step( 2, Trigger::Territory, 397, { dialogue( 4, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 2, Trigger::Talk, 1012331, { prompt( 5 ) } ).travel( 397, 5856605, true );
    step( 3, Trigger::Talk, 1012333, { dialogue( 7 ) } );
    step( SeqFinish, Trigger::Talk, 1011231, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna104 );
