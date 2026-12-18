#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Little Help (The Goblet)
class FesXms008 : public ScriptAPI::QuestRoute
{
public:
  FesXms008() : QuestRoute( 65876 )
  {
    step( 0, Trigger::Talk, 1010740, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1010746, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesXms008 );
