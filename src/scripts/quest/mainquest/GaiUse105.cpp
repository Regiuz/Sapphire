#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Resolute
class GaiUse105 : public ScriptAPI::QuestRoute
{
public:
  GaiUse105() : QuestRoute( 66715 )
  {
    step( 0, Trigger::Talk, 1006693, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007723, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006357, { prompt( 3 ), dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1006294, { dialogue( 6 ) } );
    step( 4, Trigger::Talk, 1006357, { prompt( 9 ), dialogue( 10 ) } );
    step( 5, Trigger::Talk, 1007723, { prompt( 12 ), dialogue( 13 ) } );
    step( SeqFinish, Trigger::Talk, 1006693, { dialogue( 14, HIDE_HOTBAR | CONDITION_CUTSCENE ), rewards( 15 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse105 );
