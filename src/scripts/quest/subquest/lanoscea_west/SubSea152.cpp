#include "quest/QuestRoute.h"

using namespace Sapphire;

// Mountains out of Molehills
class SubSea152 : public ScriptAPI::QuestRoute
{
public:
  SubSea152() : QuestRoute( 66679 )
  {
    step( 0, Trigger::Talk, 1003359, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 206 ).when( 403 ).count( Counter::AL, 5 );
    step( SeqFinish, Trigger::Talk, 1003359, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubSea152 );
