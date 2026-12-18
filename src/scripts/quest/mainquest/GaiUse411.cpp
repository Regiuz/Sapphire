#include "quest/QuestRoute.h"

using namespace Sapphire;

// Chasing Ivy
class GaiUse411 : public ScriptAPI::QuestRoute
{
public:
  GaiUse411() : QuestRoute( 65615 )
  {
    step( 0, Trigger::Talk, 1010010, { prompt( 0 ), dialogue( 1, HIDE_HOTBAR | CONDITION_CUTSCENE ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1010017, { dialogue( 4 ) } );
    step( 2, Trigger::Talk, 1010018, { dialogue( 6 ) } );
    step( 3, Trigger::Talk, 1010012, { dialogue( 7 ) } );
    step( 4, Trigger::Talk, 1010018, { dialogue( 8 ) } );
    step( 5, Trigger::Talk, 1010013, { dialogue( 11 ) } ).count( Counter::AL, 4, 1 );
    step( 5, Trigger::Talk, 1010014, { dialogue( 13 ) } ).count( Counter::AL, 4, 2 );
    step( 5, Trigger::Talk, 1010015, { dialogue( 15 ) } ).count( Counter::AL, 4, 3 );
    step( 5, Trigger::Talk, 1010016, { dialogue( 17 ) } ).count( Counter::AL, 4, 4 );
    step( SeqFinish, Trigger::Talk, 1010017, { rewards( 20 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse411 );
