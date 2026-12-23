#include "quest/QuestRoute.h"

using namespace Sapphire;

// Truths Untold
class ChrHdb504 : public ScriptAPI::QuestRoute
{
public:
  ChrHdb504() : QuestRoute( 66029 )
  {
    step( 0, Trigger::Talk, 1011699, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 1011707, { dialogue( 6, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1001679, { dialogue( 15, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1011712, { dialogue( 23, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1011707, { prompt( 30 ), rewards( 31, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ChrHdb504 );
