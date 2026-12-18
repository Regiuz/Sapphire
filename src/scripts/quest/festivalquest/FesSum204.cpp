#include "quest/QuestRoute.h"

using namespace Sapphire;

// 紅蓮祭の黄金の花
class FesSum204 : public ScriptAPI::QuestRoute
{
public:
  FesSum204() : QuestRoute( 67675 )
  {
    step( 0, Trigger::Talk, 1017211, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::UseItem, 5765, { dialogue( 2 ) } ).count( Counter::BL, 1 ).give( Counter::BH, 1 );
    step( 2, Trigger::UseItem, 2007166, { dialogue( 8 ) } );
    step( SeqFinish, Trigger::Talk, 1017201, { rewards( 14 ) } );
  }
};

EXPOSE_SCRIPT( FesSum204 );
