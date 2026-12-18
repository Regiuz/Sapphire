#include "quest/QuestRoute.h"

using namespace Sapphire;

// An Illuminati Incident
class HeaVna608 : public ScriptAPI::QuestRoute
{
public:
  HeaVna608() : QuestRoute( 67193 )
  {
    step( 0, Trigger::Talk, 1012097, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012416, { prompt( 4 ) } ).challenge( 112 );
    step( 2, Trigger::Talk, 1012418, { dialogue( 7 ) } );
    step( SeqFinish, Trigger::Talk, 1012097, { rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna608 );
