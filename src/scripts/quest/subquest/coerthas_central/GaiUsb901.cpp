#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ye of Little Faith
class GaiUsb901 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb901() : QuestRoute( 66460 )
  {
    step( 0, Trigger::Talk, 1006435, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 1006441, { dialogue( 2 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1006442, { dialogue( 3 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 1006443, { dialogue( 4 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1006444, { prompt( 5 ), rewards( 6, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb901 );
