#include "quest/QuestRoute.h"

using namespace Sapphire;

// Unrest in Ishgard
class HeaVna335 : public ScriptAPI::QuestRoute
{
public:
  HeaVna335() : QuestRoute( 67172 )
  {
    step( 0, Trigger::Talk, 1014110, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1012750, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna335 );
