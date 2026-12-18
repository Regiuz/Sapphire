#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Voidgate Breathes Gloomy
class JobBlm450 : public ScriptAPI::QuestRoute
{
public:
  JobBlm450() : QuestRoute( 66612 )
  {
    step( 0, Trigger::Talk, 1006753, { prompt( 0 ), prompt( 1 ) } );
    step( 1, Trigger::Talk, 2002433, { prompt( 3 ) } ).interact( 32 ).challenge( 73 );
    step( 2, Trigger::Talk, 1007866, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1007867, { dialogue( 5 ) } );
    step( SeqFinish, Trigger::Talk, 1006753, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( JobBlm450 );
