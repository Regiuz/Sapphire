#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Series of Unfortunate Events
class HeaVna116 : public ScriptAPI::QuestRoute
{
public:
  HeaVna116() : QuestRoute( 67131 )
  {
    step( 0, Trigger::Talk, 1012364, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2005418, { dialogue( 3 ) } ).interact( 41 );
    step( 2, Trigger::Talk, 2005419, { dialogue( 5 ) } ).interact( 41 );
    step( 3, Trigger::Talk, 1012366, { prompt( 6 ) } ).challenge( 104 );
    step( 4, Trigger::Territory, 401, { dialogue( 10, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1012367, { rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna116 );
