#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Brave Resolution
class HeaVna331 : public ScriptAPI::QuestRoute
{
public:
  HeaVna331() : QuestRoute( 67168 )
  {
    step( 0, Trigger::Talk, 1012731, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Territory, 351, { dialogue( 2, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1012733, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna331 );
