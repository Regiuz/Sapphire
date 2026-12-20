#include "quest/QuestRoute.h"

using namespace Sapphire;

// Get a Grip
class GaiUsb203 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb203() : QuestRoute( 66370 )
  {
    step( 0, Trigger::Talk, 1006269, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Kill, 325 ).when( 560 ).count( Counter::AL, 5 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2002052, { dialogue( 3 ) } ).interact( 11 ).ambush( 1, { 4293258 } ).protectedUntilItemUse();
    step( SeqFinish, Trigger::Talk, 1006269, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb203 );
