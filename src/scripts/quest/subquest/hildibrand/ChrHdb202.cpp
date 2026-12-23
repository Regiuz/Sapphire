#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Hammer
class ChrHdb202 : public ScriptAPI::QuestRoute
{
public:
  ChrHdb202() : QuestRoute( 66852 )
  {
    step( 0, Trigger::Talk, 1008716, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 2003664, { dialogue( 7 ) } ).interact( 1 );
    step( 2, Trigger::Talk, 2003665, { dialogue( 13 ) } ).interact( 1 );
    step( SeqFinish, Trigger::Talk, 2003666, { rewards( 23, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 1 );
  }
};

EXPOSE_SCRIPT( ChrHdb202 );
