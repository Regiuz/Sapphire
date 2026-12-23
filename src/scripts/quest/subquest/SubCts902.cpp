#include "quest/QuestRoute.h"

using namespace Sapphire;

// Fear and Odin in the Shroud
class SubCts902 : public ScriptAPI::QuestRoute
{
public:
  SubCts902() : QuestRoute( 65969 )
  {
    step( 0, Trigger::Talk, 1009294, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011250, { dialogue( 2 ) } );
    awaitDuty( 2 );
    step( SeqFinish, Trigger::Talk, 1011250, { rewards( 11, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubCts902 );
