#include "quest/QuestRoute.h"

using namespace Sapphire;

// Magiteknical Difficulties
class SubCts818 : public ScriptAPI::QuestRoute
{
public:
  SubCts818() : QuestRoute( 65700 )
  {
    step( 0, Trigger::Talk, 1006530, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006980, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 2004314 ).interact( 33 ).count( Counter::BL, 1 ).collect( Counter::CH ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 2, Trigger::Talk, 2004315 ).interact( 33 ).count( Counter::AL, 1 ).collect( Counter::CL ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 2, Trigger::Talk, 2004316 ).interact( 33 ).count( Counter::BH, 1 ).collect( Counter::DH ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( SeqFinish, Trigger::Talk, 1006980, { prompt( 12 ), rewards( 13, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubCts818 );
