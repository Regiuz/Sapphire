#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Gnathic Deity
class HeaVna313 : public ScriptAPI::QuestRoute
{
public:
  HeaVna313() : QuestRoute( 67150 )
  {
    step( 0, Trigger::Talk, 1012636, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011928, { dialogue( 4 ) } ).count( Counter::AL, 3, 1 );
    step( 1, Trigger::Talk, 1011929, { dialogue( 6 ) } ).count( Counter::AL, 3, 2 );
    step( 1, Trigger::Talk, 1011930, { dialogue( 8 ) } ).count( Counter::AL, 3, 3 );
    step( 2, Trigger::Talk, 1011931, { dialogue( 13 ) } );
    step( 3, Trigger::Kill, 4467 );
    step( 4, Trigger::Talk, 1011931, { prompt( 27 ), dialogue( 28 ) } );
    step( SeqFinish, Trigger::Talk, 1013582, { rewards( 35 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna313 );
