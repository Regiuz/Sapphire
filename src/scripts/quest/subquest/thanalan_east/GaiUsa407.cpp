#include "quest/QuestRoute.h"

using namespace Sapphire;

// Strawman Defense
class GaiUsa407 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa407() : QuestRoute( 66285 )
  {
    step( 0, Trigger::Talk, 1006207, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CL, 4 );
    step( 1, Trigger::UseItem, 2001960, { dialogue( 3, NONE ) } ).count( Counter::AH, 4, 1 );
    step( 1, Trigger::UseItem, 2001961, { dialogue( 5, NONE ) } ).count( Counter::AH, 4, 2 );
    step( 1, Trigger::UseItem, 2001962, { dialogue( 7, NONE ) } ).count( Counter::AH, 4, 3 );
    step( 1, Trigger::UseItem, 2001963, { dialogue( 9, NONE ) } ).count( Counter::AH, 4, 4 );
    step( SeqFinish, Trigger::Talk, 1006207, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa407 );
