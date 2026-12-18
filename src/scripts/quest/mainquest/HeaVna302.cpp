#include "quest/QuestRoute.h"

using namespace Sapphire;

// Alphinaud's Way
class HeaVna302 : public ScriptAPI::QuestRoute
{
public:
  HeaVna302() : QuestRoute( 67139 )
  {
    step( 0, Trigger::Talk, 1012579, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012585, { dialogue( 4, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 2, Trigger::Talk, 1011223, { prompt( 8 ), dialogue( 9, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1012588, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna302 );
