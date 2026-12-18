#include "quest/QuestRoute.h"

using namespace Sapphire;

// Forgotten but Not Gone
class JobSch300 : public ScriptAPI::QuestRoute
{
public:
  JobSch300() : QuestRoute( 66633 )
  {
    step( 0, Trigger::Talk, 1000895, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006757, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1007835, { prompt( 3 ) } ).challenge( 83 );
    step( 3, Trigger::Talk, 1007836, { dialogue( 5 ) } );
    step( SeqFinish, Trigger::Talk, 1006757, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( JobSch300 );
