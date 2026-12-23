#include "quest/QuestRoute.h"

using namespace Sapphire;

// Corpse Groom
class SubCts105 : public ScriptAPI::QuestRoute
{
public:
  SubCts105() : QuestRoute( 67060 )
  {
    step( 0, Trigger::Talk, 1001894, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 2004329, { dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 1 );
    step( 2, Trigger::Talk, 1001173, { dialogue( 5 ) } );
    awaitDuty( 3 );
    step( SeqFinish, Trigger::Talk, 1009367, { rewards( 7, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubCts105 );
