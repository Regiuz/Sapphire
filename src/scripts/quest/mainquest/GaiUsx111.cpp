#include "quest/QuestRoute.h"

using namespace Sapphire;

// Answering the Call
class GaiUsx111 : public ScriptAPI::QuestRoute
{
public:
  GaiUsx111() : QuestRoute( 67098 )
  {
    step( 0, Trigger::Talk, 1006530, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 647 ).when( 793 ).count( Counter::AL, 3 );
    step( SeqFinish, Trigger::Talk, 1006530, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsx111 );
