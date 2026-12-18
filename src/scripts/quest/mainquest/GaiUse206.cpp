#include "quest/QuestRoute.h"

using namespace Sapphire;

// Yugiri's Game
class GaiUse206 : public ScriptAPI::QuestRoute
{
public:
  GaiUse206() : QuestRoute( 66886 )
  {
    step( 0, Trigger::Talk, 1008626, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008628, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1008635, { dialogue( 4 ) } ).count( Counter::AL, 3, 1 );
    step( 2, Trigger::Talk, 1008636, { dialogue( 5 ) } ).count( Counter::AL, 3, 2 );
    step( 2, Trigger::Talk, 1008637, { dialogue( 6 ) } ).count( Counter::AL, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1008626, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse206 );
