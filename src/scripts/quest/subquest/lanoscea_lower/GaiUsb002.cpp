#include "quest/QuestRoute.h"

using namespace Sapphire;

// Tales from the Tidus Slayer
class GaiUsb002 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb002() : QuestRoute( 66345 )
  {
    step( 0, Trigger::Talk, 1006264, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 2002033, { dialogue( 3 ) } )
      .interact( 1 ).ambush( 1, { 4291274, 4291279, 4291283, 4291284, 4291285 } ).countDefeats( Counter::AL, 0 ).finalWave();
    step( SeqFinish, Trigger::Talk, 1006264, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb002 );
