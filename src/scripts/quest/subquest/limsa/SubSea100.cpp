#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sky-high
class SubSea100 : public ScriptAPI::QuestRoute
{
public:
  SubSea100() : QuestRoute( 65933 )
  {
    step( 0, Trigger::Talk, 1000972, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1003239, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubSea100 );
