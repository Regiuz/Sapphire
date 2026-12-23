#include "quest/QuestRoute.h"

using namespace Sapphire;

// Clutching at Straws
class BanAll030 : public ScriptAPI::QuestRoute
{
public:
  BanAll030() : QuestRoute( 67005 )
  {
    step( 0, Trigger::Talk, 1005565, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1009197, { prompt( 2 ), dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1009154, { dialogue( 5 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1005937, { prompt( 7 ), dialogue( 8 ) } );
    step( 4, Trigger::Talk, 1005946, { dialogue( 17 ), dialogue( 18, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).travel( 138, 4629125, true );
    step( 4, Trigger::Talk, 2004255, { dialogue( 12, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 41 ).ambush( 1, { 4745351, 4745352 } ).guardedBy( 4745347 );
    step( SeqFinish, Trigger::Talk, 1005937, { rewards( 21 ) } );
  }
};

EXPOSE_SCRIPT( BanAll030 );
