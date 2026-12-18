#include "quest/QuestRoute.h"

using namespace Sapphire;

// Alternative Medicine
class SubWil098 : public ScriptAPI::QuestRoute
{
public:
  SubWil098() : QuestRoute( 66066 )
  {
    step( 0, Trigger::Talk, 1001602, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 26 ).count( Counter::AL, 2 ).give( Counter::BH, 2 );
    step( SeqFinish, Trigger::Talk, 1001602, { prompt( 1 ), rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubWil098 );
