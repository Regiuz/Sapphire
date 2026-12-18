#include "quest/QuestRoute.h"

using namespace Sapphire;

// Reasonable /Doubt
class SubWil034 : public ScriptAPI::QuestRoute
{
public:
  SubWil034() : QuestRoute( 65762 )
  {
    step( 0, Trigger::Talk, 1002014, { prompt( 0 ) } );
    step( 1, Trigger::Emote, 1003681, { dialogue( 1 ) } ).when( 12 ).count( Counter::AL, 4, 1 );
    step( 1, Trigger::Emote, 1003682, { dialogue( 2 ) } ).when( 12 ).count( Counter::AL, 4, 2 );
    step( 1, Trigger::Emote, 1003683, { dialogue( 3 ) } ).when( 12 ).count( Counter::AL, 4, 3 );
    step( 1, Trigger::Emote, 1003684, { dialogue( 4 ) } ).when( 12 ).count( Counter::AL, 4, 4 );
    step( SeqFinish, Trigger::Talk, 1002014, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( SubWil034 );
