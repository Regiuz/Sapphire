#include "quest/QuestRoute.h"

using namespace Sapphire;

// Heart of Ice
class HeaVna326 : public ScriptAPI::QuestRoute
{
public:
  HeaVna326() : QuestRoute( 67163 )
  {
    step( 0, Trigger::Talk, 1012759, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2005459, { dialogue( 5, HIDE_HOTBAR | CONDITION_CUTSCENE ) } ).interact( 1 );
    step( SeqFinish, Trigger::Talk, 1012694, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna326 );
