#include "quest/QuestRoute.h"

using namespace Sapphire;

// Quake Me Up Before You O'Ghomoro
class GaiUsd013 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd013() : QuestRoute( 66732 )
  {
    step( 0, Trigger::Talk, 1007478, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1003281, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2003457, { dialogue( 4 ) } ).interact( 19 );
    awaitDuty( 3 );
    step( 4, Trigger::Territory, 180, { dialogue( 5, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1003281, { prompt( 6 ), dialogue( 7 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1007478, { prompt( 8 ), rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsd013 );
