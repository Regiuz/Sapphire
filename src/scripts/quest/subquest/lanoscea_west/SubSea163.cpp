#include "quest/QuestRoute.h"

using namespace Sapphire;

// My Brother's Not a Keeper
class SubSea163 : public ScriptAPI::QuestRoute
{
public:
  SubSea163() : QuestRoute( 66685 )
  {
    step( 0, Trigger::Talk, 1003450, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1006627, { prompt( 2 ), dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1003450, { dialogue( 4 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006626, { prompt( 5 ), rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubSea163 );
