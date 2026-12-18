#include "quest/QuestRoute.h"

using namespace Sapphire;

// High Society
class ManSea008 : public ScriptAPI::QuestRoute
{
public:
  ManSea008() : QuestRoute( 66226 )
  {
    step( 0, Trigger::Talk, 1003282, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1000972, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1003355, { dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1000972, { prompt( 4 ), rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( ManSea008 );
