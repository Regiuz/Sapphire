#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Performance for the Ages
class GaiUsd203 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd203() : QuestRoute( 66737 )
  {
    step( 0, Trigger::Talk, 1006725, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000768, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2002893, { dialogue( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 32 );
    step( 3, Trigger::Talk, 2002894, { dialogue( 8, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 33 ).ambush( 1, { 4502639, 4502640, 4502641 } ).guardedBy( 4499387 ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 2002896, { dialogue( 13, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 1 ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1006725, { prompt( 15 ), dialogue( 17, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsd203 );
