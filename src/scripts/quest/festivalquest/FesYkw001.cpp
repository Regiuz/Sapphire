#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Ghost Guide's Watch
class FesYkw001 : public ScriptAPI::QuestRoute
{
public:
  FesYkw001() : QuestRoute( 67677 )
  {
    step( 0, Trigger::Talk, 1017234, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1017235, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1000470, { dialogue( 5 ) } ).count( Counter::AL, 3, 1 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1000734, { dialogue( 6 ) } ).count( Counter::AL, 3, 2 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1000474, { dialogue( 7 ) } ).count( Counter::AL, 3, 3 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2007169, { prompt( 13 ), dialogue( 14, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .interact( 33 )
      .give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1017235, { prompt( 22 ), rewards( 23 ) } );
  }
};

EXPOSE_SCRIPT( FesYkw001 );
