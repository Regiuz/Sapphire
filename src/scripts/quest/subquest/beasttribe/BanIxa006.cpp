#include "IxalQuest.h"

using namespace Sapphire;

// Standing at the Helm
class BanIxa006 : public ScriptAPI::IxalQuest
{
public:
  BanIxa006() : IxalQuest( 67027 )
  {
    step( 0, Trigger::Talk, 1009204, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1003075, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1008945, { prompt( 4 ), dialogue( 5 ) } );
    delivery( 3, 1003075, { prompt( 8 ), dialogue( 9 ) }, 8132 );
    step( 4, Trigger::Talk, 1009204, { dialogue( 12, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).anyTarget();
    step( 4, Trigger::Range, 4892245, { dialogue( 13, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).anyTarget();
    step( SeqFinish, Trigger::Talk, 1009199, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( BanIxa006 );
