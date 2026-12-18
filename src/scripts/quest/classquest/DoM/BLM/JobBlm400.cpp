#include "quest/QuestRoute.h"

using namespace Sapphire;

// International Relations
class JobBlm400 : public ScriptAPI::QuestRoute
{
public:
  JobBlm400() : QuestRoute( 66611 )
  {
    step( 0, Trigger::Talk, 1006752, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006753, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1007864, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 2002535, { dialogue( 5 ) } ).interact( 32 ).ambush( 1, { 4308519 } );
    step( 4, Trigger::UseItem, 2002431, { dialogue( 6 ) } );
    step( 5, Trigger::Talk, 1007864, { dialogue( 13 ) } );
    step( 6, Trigger::Talk, 1007865, { dialogue( 17 ) } );
    step( 7, Trigger::Talk, 2002536, { dialogue( 20 ) } ).interact( 32 ).ambush( 1, { 4308522 } );
    step( 8, Trigger::UseItem, 2002432, { dialogue( 21 ) } );
    step( 9, Trigger::Talk, 1007865, { dialogue( 27 ) } );
    step( 10, Trigger::Talk, 1007863, { dialogue( 31 ) } );
    step( SeqFinish, Trigger::Talk, 1006753, { rewards( 32 ) } );
  }
};

EXPOSE_SCRIPT( JobBlm400 );
