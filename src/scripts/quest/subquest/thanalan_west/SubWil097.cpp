#include "quest/QuestRoute.h"

using namespace Sapphire;

// Angling Ankle-biters
class SubWil097 : public ScriptAPI::QuestRoute
{
public:
  SubWil097() : QuestRoute( 66041 )
  {
    step( 0, Trigger::Talk, 1002066, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 302 ).count( Counter::AL, 6 );
    step( SeqFinish, Trigger::Talk, 1002066, { rewards( 1 ) } );
  }
};

EXPOSE_SCRIPT( SubWil097 );
