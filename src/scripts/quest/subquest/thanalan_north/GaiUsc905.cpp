#include "quest/QuestRoute.h"

using namespace Sapphire;

// Crate Expectations
class GaiUsc905 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc905() : QuestRoute( 66576 )
  {
    step( 0, Trigger::Talk, 1007604, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1006642, { prompt( 2 ), dialogue( 3 ) } );
    step( SeqFinish, Trigger::Talk, 1007604, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc905 );
