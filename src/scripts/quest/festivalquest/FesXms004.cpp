#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Starlight Miracle
class FesXms004 : public ScriptAPI::QuestRoute
{
public:
  FesXms004() : QuestRoute( 65786 )
  {
    step( 0, Trigger::Talk, 1010739, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1010740, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesXms004 );
