#include "quest/QuestRoute.h"

using namespace Sapphire;

// Flame General Affairs
class HeaVna201 : public ScriptAPI::QuestRoute
{
public:
  HeaVna201() : QuestRoute( 67135 )
  {
    step( 0, Trigger::Talk, 1012387, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Territory, 198, { dialogue( 3, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 1, Trigger::Talk, 1001029, { prompt( 5 ) } ).travel( 198, 5866506, true );
    step( SeqFinish, Trigger::Talk, 1013018, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna201 );
