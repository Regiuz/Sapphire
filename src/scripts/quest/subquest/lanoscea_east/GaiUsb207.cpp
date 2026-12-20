#include "quest/QuestRoute.h"

using namespace Sapphire;

// To You from Failing Hands We Throw
class GaiUsb207 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb207() : QuestRoute( 66374 )
  {
    step( 0, Trigger::Talk, 1006270, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::AreaEmote, 4325245 ).when( 22 );
    step( 2, Trigger::Talk, 2002056 ).interact( 3 ).count( Counter::AL, 3, 1 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 2002057 ).interact( 3 ).count( Counter::AL, 3, 2 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 2002058 ).interact( 3 ).count( Counter::AL, 3, 3 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1006270, { prompt( 10 ), rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb207 );
