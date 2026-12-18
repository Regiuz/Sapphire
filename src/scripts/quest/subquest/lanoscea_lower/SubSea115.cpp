#include "quest/QuestRoute.h"

using namespace Sapphire;

// Without a Doubt
class SubSea115 : public ScriptAPI::QuestRoute
{
public:
  SubSea115() : QuestRoute( 65948 )
  {
    step( 0, Trigger::Talk, 1002238, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Emote, 1002274, { rewards( 100 ) } ).when( 12 );
  }
};

EXPOSE_SCRIPT( SubSea115 );
