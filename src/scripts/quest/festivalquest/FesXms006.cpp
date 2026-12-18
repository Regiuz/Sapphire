#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Little Help (The Lavender Beds)
class FesXms006 : public ScriptAPI::QuestRoute
{
public:
  FesXms006() : QuestRoute( 65861 )
  {
    step( 0, Trigger::Talk, 1010740, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1010744, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesXms006 );
