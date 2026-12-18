#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Wyrm's Lair
class HeaVna327 : public ScriptAPI::QuestRoute
{
public:
  HeaVna327() : QuestRoute( 67164 )
  {
    step( 0, Trigger::Talk, 1012694, { prompt( 0 ), dialogue( 1, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( 1, Trigger::Range, 5859080 ).ambush( 1, { 5885228, 5885229 } );
    step( 2, Trigger::Range, 5859083 ).ambush( 1, { 5885231, 5885232 } );
    step( 3, Trigger::Range, 5859086 ).ambush( 1, { 5885233, 5885234, 5937955 } );
    step( SeqFinish, Trigger::Talk, 1012698, { dialogue( 21, HIDE_HOTBAR | CONDITION_CUTSCENE ), rewards( 22 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna327 );
