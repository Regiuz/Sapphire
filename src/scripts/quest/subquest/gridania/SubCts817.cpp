#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Sight to Behold
class SubCts817 : public ScriptAPI::QuestRoute
{
public:
  SubCts817() : QuestRoute( 65698 )
  {
    step( 0, Trigger::Talk, 1000384, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1000375, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1009297, { prompt( 3 ), dialogue( 4 ) } );
    step( 3, Trigger::AreaEmote, 4841736, { dialogue( 7 ) } ).when( 22 );
    step( SeqFinish, Trigger::Talk, 1009297, { rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( SubCts817 );
