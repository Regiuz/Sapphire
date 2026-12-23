#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sweet Words, Shadowy Dealings
class SubPst018 : public ScriptAPI::QuestRoute
{
public:
  SubPst018() : QuestRoute( 65569 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1009949, { prompt( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1009952, { dialogue( 7 ) } );
    step( 3, Trigger::Talk, 1000768, { dialogue( 12 ) } ).count( Counter::AL, 3, 1 );
    step( 3, Trigger::Talk, 1000228, { dialogue( 14 ) } ).count( Counter::AL, 3, 2 );
    step( 3, Trigger::Talk, 1000227, { dialogue( 16 ) } ).count( Counter::AL, 3, 3 );
    step( 4, Trigger::Talk, 1009952, { dialogue( 20 ) } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1000243, { prompt( 25 ), dialogue( 26, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 6, Trigger::Talk, 1009952, { dialogue( 31, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 7, Trigger::Range, 5017664, { dialogue( 36 ) } ).ambush( 1, { 5017737, 5017738, 5017739, 5017742 } ).give( Counter::BH, 1 );
    step( 8, Trigger::Talk, 1001276, { prompt( 48 ), dialogue( 49 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( SeqFinish, Trigger::Talk, 1009953, { prompt( 54 ), rewards( 55, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubPst018 );
