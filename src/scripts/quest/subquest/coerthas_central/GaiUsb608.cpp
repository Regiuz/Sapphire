#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Rose and the Unicorn
class GaiUsb608 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb608() : QuestRoute( 66426 )
  {
    step( 0, Trigger::Talk, 1006382, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006383, { dialogue( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006384, { dialogue( 5 ), rewards( 6, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb608 );
