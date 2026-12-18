#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Path of the Righteous
class GaiUse408 : public ScriptAPI::QuestRoute
{
public:
  GaiUse408() : QuestRoute( 65611 )
  {
    step( 0, Trigger::Talk, 1006444, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010001, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1009996, { dialogue( 8, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 3, Trigger::Talk, 1010054, { dialogue( 14 ) } );
    awaitDuty( 4 );
    step( 5, Trigger::Territory, 155, { dialogue( 26, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1009996, { rewards( 27 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse408 );
