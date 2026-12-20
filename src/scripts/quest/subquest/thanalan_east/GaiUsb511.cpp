#include "quest/QuestRoute.h"

using namespace Sapphire;

// Out of Whole Cloth
class GaiUsb511 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb511() : QuestRoute( 66416 )
  {
    step( 0, Trigger::Talk, 1006365, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006366, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006365, { prompt( 3 ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb511 );
