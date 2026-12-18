#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Dainty Dilemma
class ClsRog050 : public ScriptAPI::QuestRoute
{
public:
  ClsRog050() : QuestRoute( 65646 )
  {
    step( 0, Trigger::Talk, 1009943, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010197, { dialogue( 2 ) } );
    step( 2, Trigger::Kill, 324 ).count( Counter::AL, 3 );
    step( 3, Trigger::Talk, 1010197, { dialogue( 3 ) } );
    step( 4, Trigger::Talk, 1005411, { dialogue( 5 ) } );
    step( 5, Trigger::Talk, 1010206, { dialogue( 7 ) } );
    step( 6, Trigger::Kill, 769 ).when( 3099 ).count( Counter::BH, 1 ).give( Counter::BH, 1 );
    step( 7, Trigger::Talk, 1010206, { prompt( 10 ), dialogue( 11 ) } ).give( Counter::BH, 1 );
    step( 8, Trigger::Talk, 1009943, { prompt( 12 ), dialogue( 13, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1009943, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( ClsRog050 );
