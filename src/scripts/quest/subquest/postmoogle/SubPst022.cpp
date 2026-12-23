#include "quest/QuestRoute.h"

using namespace Sapphire;

// Guildmaster, Prelate, and Plot
class SubPst022 : public ScriptAPI::QuestRoute
{
public:
  SubPst022() : QuestRoute( 65778 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1001708, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1002279, { dialogue( 7, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 3, Trigger::Talk, 1001708, { dialogue( 12 ) } );
    step( 4, Trigger::Talk, 1001711, { dialogue( 16 ) } ).count( Counter::AL, 4, 1 );
    step( 4, Trigger::Talk, 1001289, { dialogue( 17 ) } ).count( Counter::AL, 4, 2 );
    step( 4, Trigger::Talk, 1001294, { dialogue( 18 ) } ).count( Counter::AL, 4, 3 );
    step( 4, Trigger::Talk, 1001288, { dialogue( 19 ) } ).count( Counter::AL, 4, 4 );
    step( 5, Trigger::Talk, 1001708, { dialogue( 22 ) } );
    step( 6, Trigger::Talk, 2004885, { dialogue( 29 ) } ).count( Counter::AL, 4, 1 ).interact( 1 ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 2004886, { dialogue( 31 ) } ).count( Counter::AL, 4, 2 ).interact( 1 ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 2004887, { dialogue( 33 ) } ).count( Counter::AL, 4, 3 ).interact( 1 ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 2004888, { dialogue( 35 ) } ).count( Counter::AL, 4, 4 ).interact( 1 ).give( Counter::BH, 1 );
    step( 7, Trigger::Talk, 1001708, { prompt( 38 ), dialogue( 39 ) } );
    step( SeqFinish, Trigger::Talk, 2004889, { rewards( 42, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 12 );
  }
};

EXPOSE_SCRIPT( SubPst022 );
