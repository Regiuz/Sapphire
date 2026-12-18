#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Little Help (Mist)
class FesXms007 : public ScriptAPI::QuestRoute
{
public:
  FesXms007() : QuestRoute( 65874 )
  {
    step( 0, Trigger::Talk, 1010740, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1010745, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesXms007 );
