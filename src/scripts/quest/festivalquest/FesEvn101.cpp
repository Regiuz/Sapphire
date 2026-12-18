#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Journey to Remember
class FesEvn101 : public ScriptAPI::QuestRoute
{
public:
  FesEvn101() : QuestRoute( 67742 )
  {
    step( 0, Trigger::Talk, 1016143, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1016144, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Fate, 932 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1016145, { prompt( 5 ), dialogue( 6, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 4, Trigger::Fate, 933 ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1016146, { prompt( 10 ), dialogue( 11, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 6, Trigger::Fate, 934 ).give( Counter::BH, 1 );
    step( 7, Trigger::Talk, 1016147, { prompt( 15 ), dialogue( 16, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 8, Trigger::Fate, 935 );
    step( 9, Trigger::Talk, 1016145, { dialogue( 20, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1016143, { rewards( 25, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( FesEvn101 );
