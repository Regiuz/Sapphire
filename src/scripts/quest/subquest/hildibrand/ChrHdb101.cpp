#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Rise and Fall of Gentlemen
class ChrHdb101 : public ScriptAPI::QuestRoute
{
public:
  ChrHdb101() : QuestRoute( 66740 )
  {
    step( 0, Trigger::Talk, 1001285, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005709, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), dialogue( 3 ) } );
    step( 2, Trigger::Fate, 555 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1005709, { prompt( 6 ), dialogue( 7 ) } );
    step( SeqFinish, Trigger::Talk, 1005710, { dialogue( 9, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), rewards( 10, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ChrHdb101 );
