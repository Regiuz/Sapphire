#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Better Half
class HeaVna103 : public ScriptAPI::QuestRoute
{
public:
  HeaVna103() : QuestRoute( 67118 )
  {
    step( 0, Trigger::Talk, 1012323, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011192, { dialogue( 7 ) } );
    step( 2, Trigger::Talk, 1013033, { dialogue( 14, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1013036, { rewards( 19 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna103 );
