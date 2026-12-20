#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Best Inventions
class GaiUsb914 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb914() : QuestRoute( 66473 )
  {
    step( 0, Trigger::Talk, 1006461, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 132 ).when( 114 ).count( Counter::BH, 6 ).give( Counter::BH, 6 );
    step( SeqFinish, Trigger::Talk, 1006461, { prompt( 2 ), rewards( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb914 );
