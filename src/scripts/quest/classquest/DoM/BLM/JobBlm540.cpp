#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Cunning Plan
class JobBlm540 : public ScriptAPI::QuestRoute
{
public:
  JobBlm540() : QuestRoute( 67216 )
  {
    step( 0, Trigger::Talk, 1006752, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013047, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2005469, { dialogue( 5 ) } ).interact( 12 );
    step( 3, Trigger::Range, 5854728 ).ambush( 1, { 5854716, 5854715 } );
    step( 4, Trigger::Talk, 1013048, { dialogue( 15 ) } );
    step( SeqFinish, Trigger::Talk, 1006752, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( JobBlm540 );
