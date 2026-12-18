#include "quest/QuestRoute.h"

using namespace Sapphire;

// Out to Dry
class SubSea102 : public ScriptAPI::QuestRoute
{
public:
  SubSea102() : QuestRoute( 65935 )
  {
    step( 0, Trigger::Talk, 1003242, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 326 ).count( Counter::AL, 5 );
    step( SeqFinish, Trigger::Talk, 1003242, { rewards( 1 ) } );
  }
};

EXPOSE_SCRIPT( SubSea102 );
