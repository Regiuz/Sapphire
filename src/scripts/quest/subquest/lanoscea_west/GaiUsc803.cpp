#include "quest/QuestRoute.h"

using namespace Sapphire;

// Long Walk off a Short Pier
class GaiUsc803 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc803() : QuestRoute( 66563 )
  {
    step( 0, Trigger::Talk, 1006618, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006621, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 2002454, { dialogue( 5 ) } ).interact( 1 ).ambush( 1, { 4308997, 4308998, 4308999 } ).countDefeats( Counter::AL, 0 );
    step( 3, Trigger::Talk, 1006619, { dialogue( 10 ) } );
    step( SeqFinish, Trigger::Talk, 1006614, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc803 );
