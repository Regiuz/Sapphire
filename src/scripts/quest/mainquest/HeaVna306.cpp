#include "quest/QuestRoute.h"

using namespace Sapphire;

// Camp of the Convictors
class HeaVna306 : public ScriptAPI::QuestRoute
{
public:
  HeaVna306() : QuestRoute( 67143 )
  {
    step( 0, Trigger::Talk, 1012765, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011910, { dialogue( 5 ) } ).count( Counter::AL, 3, 1 );
    step( 1, Trigger::Talk, 1013435, { dialogue( 7 ) } ).count( Counter::AL, 3, 2 );
    step( 1, Trigger::Talk, 1013436, { dialogue( 9 ) } ).count( Counter::AL, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1012283, { rewards( 14 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna306 );
