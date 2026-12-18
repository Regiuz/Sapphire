#include "quest/QuestRoute.h"

using namespace Sapphire;

// Destruction in the Name of Justice
class JobBlm580 : public ScriptAPI::QuestRoute
{
public:
  JobBlm580() : QuestRoute( 67218 )
  {
    step( 0, Trigger::Talk, 1006752, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013059, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1013060, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1013061, { dialogue( 6 ) } );
    step( 4, Trigger::Talk, 1013062, { dialogue( 8 ) } ).interact( 26 ).count( Counter::AL, 3, 1 );
    step( 4, Trigger::Talk, 1013063, { dialogue( 9 ) } ).interact( 26 ).count( Counter::AL, 3, 2 );
    step( 4, Trigger::Talk, 1013064, { dialogue( 10 ) } ).interact( 26 ).count( Counter::AL, 3, 3 );
    step( 5, Trigger::Talk, 1013065, { dialogue( 14 ), prompt( 15 ) } ).challenge( 114 );
    step( SeqFinish, Trigger::Talk, 1006752, { rewards( 21 ) } );
  }
};

EXPOSE_SCRIPT( JobBlm580 );
