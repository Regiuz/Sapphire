#include "quest/QuestRoute.h"

using namespace Sapphire;

// Better Left Unfound
class SubPst026 : public ScriptAPI::QuestRoute
{
public:
  SubPst026() : QuestRoute( 66032 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1006279, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1011650, { dialogue( 5 ) } );
    step( 3, Trigger::Emote, 1011650, { dialogue( 10 ) } ).when( 35 );
    step( 4, Trigger::Talk, 1011651, { dialogue( 14 ) } );
    step( SeqFinish, Trigger::Talk, 1011652, { rewards( 18, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubPst026 );
