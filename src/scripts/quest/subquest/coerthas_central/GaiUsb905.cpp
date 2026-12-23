#include "quest/QuestRoute.h"

using namespace Sapphire;

// Cleaning Out the Dead
class GaiUsb905 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb905() : QuestRoute( 66464 )
  {
    step( 0, Trigger::Talk, 1006452, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002589 ).interact( 1 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006456, { prompt( 6 ), rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb905 );
