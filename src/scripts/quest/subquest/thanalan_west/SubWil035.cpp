#include "quest/QuestRoute.h"

using namespace Sapphire;

// Greasing the Cogs
class SubWil035 : public ScriptAPI::QuestRoute
{
public:
  SubWil035() : QuestRoute( 65763 )
  {
    step( 0, Trigger::Talk, 1002027, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 187 ).count( Counter::AL, 4 ).give( Counter::BH, 4 );
    step( SeqFinish, Trigger::Talk, 1002049, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( SubWil035 );
