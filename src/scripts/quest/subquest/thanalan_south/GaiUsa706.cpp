#include "quest/QuestRoute.h"

using namespace Sapphire;

// Corpse Confrontation
class GaiUsa706 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa706() : QuestRoute( 66315 )
  {
    step( 0, Trigger::Talk, 1006226, { prompt( 0 ) } );
    step( 1, Trigger::Range, 4283978 ).ambush( 1, { 4284061, 4284063, 4284064, 4284065, 4284066, 4284067 } );
    step( SeqFinish, Trigger::Talk, 1006226, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa706 );
