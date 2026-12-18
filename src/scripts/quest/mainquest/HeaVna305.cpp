#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sounding Out the Amphitheatre
class HeaVna305 : public ScriptAPI::QuestRoute
{
public:
  HeaVna305() : QuestRoute( 67142 )
  {
    step( 0, Trigger::Talk, 1012600, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011905, { prompt( 5 ) } ).challenge( 108 );
    step( 2, Trigger::Talk, 1012604, { dialogue( 12 ) } );
    step( SeqFinish, Trigger::Talk, 1011907, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna305 );
