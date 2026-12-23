#include "quest/QuestRoute.h"

using namespace Sapphire;

// Gale-force Warning
class GaiUsd012 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd012() : QuestRoute( 66731 )
  {
    step( 0, Trigger::Talk, 1000168, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003456, { dialogue( 3 ), dialogue( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 19 );
    awaitDuty( 2 );
    step( 3, Trigger::Territory, 155, { dialogue( 6, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), dialogue( 7, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1000168, { prompt( 8 ), dialogue( 9 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1007478, { prompt( 10 ), rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsd012 );
