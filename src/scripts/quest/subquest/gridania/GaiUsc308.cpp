#include "quest/QuestRoute.h"

using namespace Sapphire;

// Better Late than Never
class GaiUsc308 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc308() : QuestRoute( 66511 )
  {
    step( 0, Trigger::Talk, 1006710, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006492, { prompt( 2 ), rewards( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1000106, { prompt( 4 ) } ).travel( 132, 4103392, true );
  }
};

EXPOSE_SCRIPT( GaiUsc308 );
