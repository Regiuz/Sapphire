#include "quest/QuestRoute.h"

using namespace Sapphire;

// You'll Never Go Back
class JobBlm350 : public ScriptAPI::QuestRoute
{
public:
  JobBlm350() : QuestRoute( 66610 )
  {
    step( 0, Trigger::Talk, 1006752, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002534, { dialogue( 2 ) } ).interact( 32 ).ambush( 1, { 4308253, 4308254, 4308257 } );
    step( 2, Trigger::UseItem, 2002430, { dialogue( 4 ) } );
    step( SeqFinish, Trigger::Talk, 1006752, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( JobBlm350 );
