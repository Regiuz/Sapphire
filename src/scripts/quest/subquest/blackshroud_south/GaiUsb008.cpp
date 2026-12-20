#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Penitent Man
class GaiUsb008 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb008() : QuestRoute( 66351 )
  {
    step( 0, Trigger::Talk, 1006279, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2002038, { dialogue( 3 ) } ).interact( 3 ).ambush( 1, { 4292783 } ).protectedUntilItemUse();
    step( 2, Trigger::Talk, 2002039, { dialogue( 5 ) } ).interact( 1 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006279, { prompt( 8 ), rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb008 );
