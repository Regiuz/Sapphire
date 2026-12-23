#include "IxalQuest.h"

using namespace Sapphire;

// Spread Your Wings and Soar
class BanIxa008 : public ScriptAPI::IxalQuest
{
public:
  BanIxa008() : IxalQuest( 67029 )
  {
    step( 0, Trigger::Talk, 1009199, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1009218, { prompt( 2 ), dialogue( 3 ) } );
    delivery( 2, 1009199, { prompt( 6 ), dialogue( 7 ) }, 8133 );
    step( 3, Trigger::Talk, 1009629, { dialogue( 10 ) } ).give( Counter::BH, 1 );
    step( 4, Trigger::UseItem, 2004448, { dialogue( 15 ) } );
    step( 5, Trigger::Talk, 1009629, { dialogue( 18 ) } ).give( Counter::BH, 2 );
    step( 6, Trigger::UseItem, 2004449, { dialogue( 21 ) } ).count( Counter::AL, 2, 1 ).give( Counter::BH, 1 );
    step( 6, Trigger::UseItem, 2004450, { dialogue( 23 ) } ).count( Counter::AL, 2, 2 ).give( Counter::BH, 1 );
    step( 7, Trigger::UseItem, 2004451, { dialogue( 30 ) } );
    step( 8, Trigger::Talk, 1009629, { dialogue( 39 ) } );
    step( 9, Trigger::Talk, 1009693, { dialogue( 48, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 10, Trigger::Talk, 1009199, { dialogue( 51, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 11, Trigger::Talk, 1009707, { dialogue( 53 ) } ).give( Counter::BH, 1 );
    step( 12, Trigger::Talk, 1009199, { prompt( 61 ), dialogue( 62 ) } );
    delivery( 13, 1009707, { prompt( 70 ), dialogue( 71 ), dialogue( 72, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) }, 8134 );
    step( 14, Trigger::Talk, 1009204, { dialogue( 81 ) } );
    step( SeqFinish, Trigger::Talk, 1009294, { rewards( 83 ) } );
  }
};

EXPOSE_SCRIPT( BanIxa008 );
