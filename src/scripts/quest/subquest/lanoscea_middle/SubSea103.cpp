#include "quest/QuestRoute.h"

using namespace Sapphire;

// Keeping It Fresh
class SubSea103 : public ScriptAPI::QuestRoute
{
public:
  SubSea103() : QuestRoute( 65936 )
  {
    step( 0, Trigger::Talk, 1003243, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 59 ).count( Counter::AL, 3 ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1003243, { prompt( 1 ), rewards( 100 ) } );
  }
};

EXPOSE_SCRIPT( SubSea103 );
