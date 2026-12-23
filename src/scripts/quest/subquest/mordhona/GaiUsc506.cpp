#include "quest/QuestRoute.h"

using namespace Sapphire;

// Moon Sliver and Me
class GaiUsc506 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc506() : QuestRoute( 66530 )
  {
    step( 0, Trigger::Talk, 1006550, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 2002211, { dialogue( 3 ) } ).interact( 12 ).ambush( 1, { 4298747 } ).protectedUntilItemUse( Counter::BL ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006550, { prompt( 4 ), rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc506 );
