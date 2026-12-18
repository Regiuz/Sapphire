#include "quest/QuestRoute.h"

using namespace Sapphire;

// Feint and Strike
class ManSea007 : public ScriptAPI::QuestRoute
{
public:
  ManSea007() : QuestRoute( 66080 )
  {
    step( 0, Trigger::Talk, 1000972, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1003282, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1003283, { prompt( 4 ) } ).challenge( 36 );
    step( SeqFinish, Trigger::Talk, 1003282, { dialogue( 10, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), dialogue( 11 ), rewards( 12, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ManSea007 );
