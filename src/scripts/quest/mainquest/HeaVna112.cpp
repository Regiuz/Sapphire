#include "quest/QuestRoute.h"

using namespace Sapphire;

// An Indispensable Ally
class HeaVna112 : public ScriptAPI::QuestRoute
{
public:
  HeaVna112() : QuestRoute( 67127 )
  {
    step( 0, Trigger::Talk, 1011952, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012354, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1012355, { dialogue( 5 ) } );
    step( SeqFinish, Trigger::Talk, 1011952, { rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna112 );
