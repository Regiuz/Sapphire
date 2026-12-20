#include "quest/QuestRoute.h"

using namespace Sapphire;

// It Won't Work
class GaiUsb212 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb212() : QuestRoute( 66379 )
  {
    step( 0, Trigger::Talk, 1006305, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006308, { dialogue( 2 ) } ).count( Counter::AL, 2, 1 );
    step( 1, Trigger::Talk, 1006309, { dialogue( 3 ) } ).count( Counter::AL, 2, 2 );
    step( SeqFinish, Trigger::Talk, 1006305, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb212 );
