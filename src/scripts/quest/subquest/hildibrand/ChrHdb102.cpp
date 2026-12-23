#include "quest/QuestRoute.h"

using namespace Sapphire;

// Back in the Saddle
class ChrHdb102 : public ScriptAPI::QuestRoute
{
public:
  ChrHdb102() : QuestRoute( 66741 )
  {
    step( 0, Trigger::Talk, 1005711, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1004331, { dialogue( 3 ) } ).count( Counter::AH, 3, 1 );
    step( 1, Trigger::Talk, 1001313, { dialogue( 4 ) } ).count( Counter::AH, 3, 2 );
    step( 1, Trigger::Talk, 1004333, { dialogue( 5 ) } ).count( Counter::AH, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1001285, { rewards( 7, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ChrHdb102 );
