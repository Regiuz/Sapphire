#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Difference of Opinion
class HeaVna507 : public ScriptAPI::QuestRoute
{
public:
  HeaVna507() : QuestRoute( 67184 )
  {
    step( 0, Trigger::Talk, 1014575, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013100, { dialogue( 6 ) } );
    step( SeqFinish, Trigger::Talk, 1012195, { rewards( 13 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna507 );
