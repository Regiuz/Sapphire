#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Case of Indecency
class ChrHdb304 : public ScriptAPI::QuestRoute
{
public:
  ChrHdb304() : QuestRoute( 66977 )
  {
    step( 0, Trigger::Talk, 1009341, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009351, { dialogue( 7, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1009347, { dialogue( 14 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1009348, { prompt( 19 ), dialogue( 20, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1009345, { prompt( 29 ), dialogue( 30 ) } );
    step( SeqFinish, Trigger::Talk, 2004328, { rewards( 36, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ChrHdb304 );
