#include "quest/QuestRoute.h"

using namespace Sapphire;

// Reconnaissance Lost
class HeaVna108 : public ScriptAPI::QuestRoute
{
public:
  HeaVna108() : QuestRoute( 67123 )
  {
    step( 0, Trigger::Talk, 1011231, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012334, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1012404, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1012338, { dialogue( 5 ) } );
    step( 4, Trigger::Range, 5856600 ).ambush( 1, { 5856587, 5856588, 5856589 } );
    step( SeqFinish, Trigger::Talk, 1012340, { rewards( 14 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna108 );
