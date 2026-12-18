#include "quest/QuestRoute.h"

using namespace Sapphire;

// Moghan's Trial
class HeaVna319 : public ScriptAPI::QuestRoute
{
public:
  HeaVna319() : QuestRoute( 67156 )
  {
    step( 0, Trigger::Talk, 1012078, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2005455 ).interact( 1 ).count( Counter::AL, 3, 1 );
    step( 1, Trigger::Talk, 2005454 ).interact( 1 ).count( Counter::AL, 3, 2 );
    step( 1, Trigger::Talk, 2005453 ).interact( 1 ).count( Counter::AL, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1012078, { prompt( 9 ), rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna319 );
