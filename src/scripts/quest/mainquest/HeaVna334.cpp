#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Song Begins
class HeaVna334 : public ScriptAPI::QuestRoute
{
public:
  HeaVna334() : QuestRoute( 67171 )
  {
    step( 0, Trigger::Talk, 1012746, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1013172, { dialogue( 3, HIDE_HOTBAR | CONDITION_CUTSCENE ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna334 );
