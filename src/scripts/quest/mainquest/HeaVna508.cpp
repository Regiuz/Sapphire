#include "quest/QuestRoute.h"

using namespace Sapphire;

// One Good Turn
class HeaVna508 : public ScriptAPI::QuestRoute
{
public:
  HeaVna508() : QuestRoute( 67185 )
  {
    step( 0, Trigger::Talk, 1013386, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1013111, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna508 );
