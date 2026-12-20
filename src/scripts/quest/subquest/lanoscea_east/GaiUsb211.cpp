#include "quest/QuestRoute.h"

using namespace Sapphire;

// Put a Cork in It
class GaiUsb211 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb211() : QuestRoute( 66378 )
  {
    step( 0, Trigger::Talk, 1006306, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 384 ).when( 684 ).count( Counter::BH, 5 ).give( Counter::BH, 5 );
    step( SeqFinish, Trigger::Talk, 1006306, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb211 );
