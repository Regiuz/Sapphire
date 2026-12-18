#include "quest/QuestRoute.h"

using namespace Sapphire;

// Walk of Shame
class SubSea153 : public ScriptAPI::QuestRoute
{
public:
  SubSea153() : QuestRoute( 66680 )
  {
    step( 0, Trigger::Talk, 1003359, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006614, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( SubSea153 );
