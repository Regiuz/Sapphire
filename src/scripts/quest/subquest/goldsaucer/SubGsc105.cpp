#include "quest/QuestRoute.h"

using namespace Sapphire;

// So You Think You Can Ride This Chocobo
class SubGsc105 : public ScriptAPI::QuestRoute
{
public:
  SubGsc105() : QuestRoute( 66101 )
  {
    step( 0, Trigger::Talk, 1010472, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1010464, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubGsc105 );
