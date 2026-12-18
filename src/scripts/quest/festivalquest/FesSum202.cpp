#include "quest/QuestRoute.h"

using namespace Sapphire;

// 紅蓮祭の赤き拳
class FesSum202 : public ScriptAPI::QuestRoute
{
public:
  FesSum202() : QuestRoute( 67673 )
  {
    step( 0, Trigger::Talk, 1017211, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1017215, { dialogue( 2 ) } );
    step( 2, Trigger::Hit, 2007136, { dialogue( 5 ) } ).when( 6143 );
    step( 3, Trigger::Hit, 2007137, { dialogue( 11 ) } ).when( 6143 );
    step( 4, Trigger::Hit, 2007140, { dialogue( 19 ) } ).when( 6143 ).count( Counter::AH, 2, 1 );
    step( 4, Trigger::Hit, 2007141, { dialogue( 21 ) } ).when( 6143 ).count( Counter::AH, 2, 2 );
    step( 5, Trigger::Talk, 1017218, { dialogue( 31 ) } );
    step( SeqFinish, Trigger::Talk, 1017201, { rewards( 38 ) } );
  }
};

EXPOSE_SCRIPT( FesSum202 );
