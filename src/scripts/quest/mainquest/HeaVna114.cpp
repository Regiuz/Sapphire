#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sense of Urgency
class HeaVna114 : public ScriptAPI::QuestRoute
{
public:
  HeaVna114() : QuestRoute( 67129 )
  {
    step( 0, Trigger::Talk, 1012060, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Emote, 1013498, { dialogue( 3 ) } ).when( 30 ).count( Counter::AL, 3, 1 );
    step( 1, Trigger::Emote, 1012359, { dialogue( 7 ) } ).when( 30 ).count( Counter::AL, 3, 2 );
    step( 1, Trigger::Emote, 1012360, { dialogue( 10 ) } ).when( 30 ).count( Counter::AL, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1012060, { rewards( 13 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna114 );
