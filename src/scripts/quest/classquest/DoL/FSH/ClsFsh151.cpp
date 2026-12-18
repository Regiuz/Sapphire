#include "quest/QuestRoute.h"

using namespace Sapphire;

// Every Fish Has a Silver Lining
class ClsFsh151 : public ScriptAPI::QuestRoute
{
public:
  ClsFsh151() : QuestRoute( 66647 )
  {
    step( 0, Trigger::Talk, 1000857, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1003516, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1000857, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1000856, { dialogue( 4 ) } );
    step( 4, Trigger::Talk, 1003516, { prompt( 5 ), dialogue( 6 ) } ).deliver( { { 4882, 5 } } );
    step( SeqFinish, Trigger::Talk, 1000857, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( ClsFsh151 );
