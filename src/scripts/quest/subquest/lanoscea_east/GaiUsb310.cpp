#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Wind, It Passes
class GaiUsb310 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb310() : QuestRoute( 66387 )
  {
    step( 0, Trigger::Talk, 1006273, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 133 ).when( 115 ).count( Counter::BH, 3 ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 2002063, { prompt( 2 ), dialogue( 3 ) } ).interact( 1 ).ambush( 1, { 4293303 } );
    step( SeqFinish, Trigger::Talk, 1006273, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb310 );
