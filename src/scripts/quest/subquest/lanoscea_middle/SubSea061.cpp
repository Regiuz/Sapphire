#include "quest/QuestRoute.h"

using namespace Sapphire;

// Orange Crush
class SubSea061 : public ScriptAPI::QuestRoute
{
public:
  SubSea061() : QuestRoute( 66009 )
  {
    step( 0, Trigger::Talk, 1002628, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 341 ).count( Counter::AL, 5 );
    step( SeqFinish, Trigger::Talk, 1002628, { rewards( 1 ) } );
  }
};

EXPOSE_SCRIPT( SubSea061 );
