#include "quest/QuestRoute.h"

using namespace Sapphire;

// Fire and Blood
class HeaVna403 : public ScriptAPI::QuestRoute
{
public:
  HeaVna403() : QuestRoute( 67175 )
  {
    step( 0, Trigger::Talk, 1013260, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2005551, { dialogue( 3 ) } ).interact( 50 );
    step( 2, Trigger::Talk, 2005550, { dialogue( 6, HIDE_HOTBAR | CONDITION_CUTSCENE ) } ).interact( 50 );
    step( 3, Trigger::Talk, 1012768, { dialogue( 8 ) } );
    step( 4, Trigger::Talk, 1012773, { prompt( 14 ) } ).challenge( 109 );
    step( SeqFinish, Trigger::Talk, 1012780, { rewards( 20 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna403 );
