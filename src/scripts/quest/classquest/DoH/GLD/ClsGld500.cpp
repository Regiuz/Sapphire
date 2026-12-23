#include "quest/QuestRoute.h"

using namespace Sapphire;

// Jaded
class ClsGld500 : public ScriptAPI::QuestRoute
{
public:
  ClsGld500() : QuestRoute( 66194 )
  {
    step( 0, Trigger::Talk, 1004093, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1004093, { prompt( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 4514, 1, true, false, 5631 } } );
    step( 2, Trigger::Talk, 1004093, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1006035, { dialogue( 5, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1004093, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( ClsGld500 );
