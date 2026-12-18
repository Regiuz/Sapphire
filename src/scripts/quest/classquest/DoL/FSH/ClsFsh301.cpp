#include "quest/QuestRoute.h"

using namespace Sapphire;

// Like Fish Passing in the Night
class ClsFsh301 : public ScriptAPI::QuestRoute
{
public:
  ClsFsh301() : QuestRoute( 66650 )
  {
    step( 0, Trigger::Talk, 1000857, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1003628, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1000856, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1003628, { dialogue( 4 ), prompt( 5 ), dialogue( 6 ) } ).deliver( { { 4898, 10 } } );
    step( SeqFinish, Trigger::Talk, 1000857, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( ClsFsh301 );
