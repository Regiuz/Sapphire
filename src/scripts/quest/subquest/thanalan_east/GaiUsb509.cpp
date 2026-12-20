#include "quest/QuestRoute.h"

using namespace Sapphire;

// Bury Me Not on the Lone Prairie
class GaiUsb509 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb509() : QuestRoute( 66414 )
  {
    step( 0, Trigger::Talk, 1003958, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1000580, { prompt( 2 ), dialogue( 3 ), dialogue( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1003958, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb509 );
