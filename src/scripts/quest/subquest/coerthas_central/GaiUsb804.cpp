#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Cup of Joy
class GaiUsb804 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb804() : QuestRoute( 66449 )
  {
    step( 0, Trigger::Talk, 1006427, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006428, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006429, { prompt( 3 ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb804 );
