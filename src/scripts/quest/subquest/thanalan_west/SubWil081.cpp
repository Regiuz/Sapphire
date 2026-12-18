#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Perfect Swarm
class SubWil081 : public ScriptAPI::QuestRoute
{
public:
  SubWil081() : QuestRoute( 65865 )
  {
    step( 0, Trigger::Talk, 1002061, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 136 ).count( Counter::AL, 4 );
    step( SeqFinish, Trigger::Talk, 1002058, { rewards( 1 ) } );
  }
};

EXPOSE_SCRIPT( SubWil081 );
