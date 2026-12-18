#include "quest/QuestRoute.h"

using namespace Sapphire;

// Black Books
class JobBlm501 : public ScriptAPI::QuestRoute
{
public:
  JobBlm501() : QuestRoute( 67214 )
  {
    step( 0, Trigger::Talk, 1006752, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013042, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1013043, { dialogue( 6 ) } );
    step( SeqFinish, Trigger::Talk, 1006752, { rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( JobBlm501 );
