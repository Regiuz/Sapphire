#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Price of Principles
class GaiUse101 : public ScriptAPI::QuestRoute
{
public:
  GaiUse101() : QuestRoute( 66711 )
  {
    step( 0, Trigger::Talk, 1006693, { prompt( 0 ), dialogue( 1, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 1, Trigger::Talk, 1007533, { dialogue( 2 ) } ).count( Counter::AL, 5, 1 );
    step( 1, Trigger::Talk, 1007534, { dialogue( 3 ) } ).count( Counter::AL, 5, 2 );
    step( 1, Trigger::Talk, 1007531, { dialogue( 4 ) } ).count( Counter::AL, 5, 3 );
    step( 1, Trigger::Talk, 1007530, { dialogue( 5 ) } ).count( Counter::AL, 5, 4 );
    step( 1, Trigger::Talk, 1007478, { dialogue( 6 ) } ).count( Counter::AL, 5, 5 );
    step( SeqFinish, Trigger::Talk, 1007722, { rewards( 8, HIDE_HOTBAR | CONDITION_CUTSCENE ) } ).restoreView();
  }
};

EXPOSE_SCRIPT( GaiUse101 );
