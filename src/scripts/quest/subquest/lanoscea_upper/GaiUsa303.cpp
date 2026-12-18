#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Hottest of Box Lunches
class GaiUsa303 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa303() : QuestRoute( 66271 )
  {
    step( 0, Trigger::Talk, 1006194, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006195, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa303 );
