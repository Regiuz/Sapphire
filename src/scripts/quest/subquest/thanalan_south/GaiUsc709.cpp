#include "quest/QuestRoute.h"

using namespace Sapphire;

// What's It to U
class GaiUsc709 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc709() : QuestRoute( 66557 )
  {
    step( 0, Trigger::Talk, 1004917, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006599, { dialogue( 2 ) } ).count( Counter::AL, 4, 1 );
    step( 1, Trigger::Talk, 1006600, { dialogue( 3 ) } ).count( Counter::AL, 4, 2 );
    step( 1, Trigger::Talk, 1006601, { dialogue( 4 ) } ).count( Counter::AL, 4, 3 );
    step( 1, Trigger::Talk, 1006602, { dialogue( 5 ) } ).count( Counter::AL, 4, 4 );
    step( SeqFinish, Trigger::Talk, 1004917, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc709 );
