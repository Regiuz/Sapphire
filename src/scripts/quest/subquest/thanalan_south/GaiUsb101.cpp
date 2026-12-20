#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Drake Exception
class GaiUsb101 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb101() : QuestRoute( 66356 )
  {
    step( 0, Trigger::Talk, 1004917, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Kill, 190 ).when( 264 ).count( Counter::BH, 7 ).give( Counter::BH, 7 );
    step( SeqFinish, Trigger::Talk, 1004917, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb101 );
