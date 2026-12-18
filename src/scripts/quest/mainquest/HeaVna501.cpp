#include "quest/QuestRoute.h"

using namespace Sapphire;

// In Search of the Soleil
class HeaVna501 : public ScriptAPI::QuestRoute
{
public:
  HeaVna501() : QuestRoute( 67178 )
  {
    step( 0, Trigger::Talk, 1013384, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1013261, { rewards( 4, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
  }
};

EXPOSE_SCRIPT( HeaVna501 );
