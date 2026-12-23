#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sudul Eht Nioj
class SubPst019 : public ScriptAPI::QuestRoute
{
public:
  SubPst019() : QuestRoute( 65572 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1009781, { prompt( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::BL, 2 ).give( Counter::CH, 2 );
    step( 2, Trigger::Talk, 1001859, { prompt( 9 ), dialogue( 10 ) } ).count( Counter::AL, 2, 1 ).spend( Counter::CH );
    step( 2, Trigger::Talk, 1009789, { prompt( 12 ), dialogue( 13 ) } ).count( Counter::AL, 2, 2 ).spend( Counter::CH );
    step( 2, Trigger::Talk, 2004614, { dialogue( 15, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2004614, { dialogue( 16 ) } ).count( Counter::BH, 2, 3 ).spend( Counter::BL );
    step( 2, Trigger::Talk, 2004616, { dialogue( 17, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2004616, { dialogue( 18 ) } ).count( Counter::BH, 2, 4 ).spend( Counter::BL );
    step( 3, Trigger::Talk, 1009785, { dialogue( 26 ) } );
    step( 4, Trigger::Emote, 1001675, { dialogue( 38 ) } ).when( 41 );
    step( 5, Trigger::Talk, 1009792, { dialogue( 42 ) } );
    step( 6, Trigger::Talk, 1009791, { dialogue( 45, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 7, Trigger::Range, 4999799, { dialogue( 48 ) } ).ambush( 1, { 4999698, 4999699, 4999700 } );
    step( SeqFinish, Trigger::Talk, 1009794, { rewards( 57, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubPst019 );
