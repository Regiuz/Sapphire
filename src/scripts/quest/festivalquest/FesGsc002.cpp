#include "quest/QuestRoute.h"

using namespace Sapphire;

// An Inspector's Gadget
class FesGsc002 : public ScriptAPI::QuestRoute
{
public:
  FesGsc002() : QuestRoute( 67671 )
  {
    step( 0, Trigger::Talk, 1017080, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1011040, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesGsc002 );
