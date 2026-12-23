#include "IxalQuest.h"

using namespace Sapphire;

// Never Be Royal
class BanIxa007 : public ScriptAPI::IxalQuest
{
public:
  BanIxa007() : IxalQuest( 67028 )
  {
    step( 0, Trigger::Talk, 1009199, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009615, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1009616, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1009617, { dialogue( 10 ) } );
    step( 4, Trigger::Talk, 1009219, { dialogue( 19 ) } ).give( Counter::BH, 1 );
    step( 5, Trigger::UseItem, 2004447, { dialogue( 29 ) } );
    step( 6, Trigger::Talk, 1009617, { dialogue( 41 ) } );
    step( 7, Trigger::Talk, 1009618, { dialogue( 51 ) } );
    step( SeqFinish, Trigger::Talk, 1009199, { rewards( 63, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( BanIxa007 );
