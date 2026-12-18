#include "quest/QuestRoute.h"

using namespace Sapphire;

// Onward to Sharlayan
class HeaVna605 : public ScriptAPI::QuestRoute
{
public:
  HeaVna605() : QuestRoute( 67190 )
  {
    step( 0, Trigger::Talk, 1012400, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012401, { dialogue( 3 ) } );
    step( SeqFinish, Trigger::Talk, 1012406, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna605 );
