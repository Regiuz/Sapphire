#include "quest/QuestRoute.h"

using namespace Sapphire;

// Accept No Imitations
class ClsTan010 : public ScriptAPI::QuestRoute
{
public:
  ClsTan010() : QuestRoute( 65602 )
  {
    step( 0, Trigger::Talk, 1000691, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1003676, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1000691, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1000286, { prompt( 5 ), dialogue( 6, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 3206, 1, true, false, 5696 } } );
    step( SeqFinish, Trigger::Talk, 1000691, { rewards( 7, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ClsTan010 );
