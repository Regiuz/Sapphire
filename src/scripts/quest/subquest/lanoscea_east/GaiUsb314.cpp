#include "quest/QuestRoute.h"

using namespace Sapphire;

// In the Company of Heroes
class GaiUsb314 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb314() : QuestRoute( 66391 )
  {
    step( 0, Trigger::Talk, 1006676, { prompt( 0 ), dialogue( 1 ),
                                      dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 1006314, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 2002598, { dialogue( 27, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 1 );

    // Each guest counts once, even when revisiting the banquet after relogging.
    step( 3, Trigger::Talk, 1006266, { dialogue( 51 ) } ).count( Counter::AH, 5 ).mark( Counter::AL );
    step( 3, Trigger::Talk, 1006317, { dialogue( 53 ) } ).count( Counter::AH, 5 ).mark( Counter::BH );
    step( 3, Trigger::Talk, 1006316, { dialogue( 55 ) } ).count( Counter::AH, 5 ).mark( Counter::BL );
    step( 3, Trigger::Talk, 1006318, { dialogue( 57 ) } ).count( Counter::AH, 5 ).mark( Counter::CH );
    step( 3, Trigger::Talk, 1006319, { dialogue( 59 ) } ).count( Counter::AH, 5 ).mark( Counter::CL );
    step( SeqFinish, Trigger::Talk, 1006676, { rewards( 75, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );

    step( 2, Trigger::Talk, 1006314, { dialogue( 29 ) } ).withoutProgress();
    step( 3, Trigger::Talk, 1006314, { dialogue( 63 ) } ).withoutProgress();
    step( SeqFinish, Trigger::Talk, 1006314, { dialogue( 77 ) } ).withoutProgress();
    constexpr uint16_t repeat[] = { 56, 54, 58, 61 };
    for( uint16_t i = 0; i < 4; ++i )
    {
      step( 1, Trigger::Talk, 1006316 + i, { dialogue( 6 + i ) } ).withoutProgress();
      step( 2, Trigger::Talk, 1006316 + i, { dialogue( 31 + i ) } ).withoutProgress();
      step( 3, Trigger::Talk, 1006316 + i, { dialogue( repeat[ i ] ) } ).withoutProgress();
      step( SeqFinish, Trigger::Talk, 1006316 + i, { dialogue( 79 + i ) } ).withoutProgress();
    }
  }
};

EXPOSE_SCRIPT( GaiUsb314 );
