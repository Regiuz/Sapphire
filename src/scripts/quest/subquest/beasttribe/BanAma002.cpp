#include "quest/QuestRoute.h"

using namespace Sapphire;

// Brotherhood of Ash
class BanAma002 : public ScriptAPI::QuestRoute
{
public:
  BanAma002() : QuestRoute( 66754 )
  {
    step( 0, Trigger::Talk, 1005553, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 2002931, { dialogue( 3 ) } ).interact( 12 ).ambush( 1, { 4507096, 4507097, 4507098 } );
    step( 2, Trigger::Talk, 1005579, { dialogue( 18 ) } );
    step( 3, Trigger::Talk, 1005578, { dialogue( 32 ) } );
    step( SeqFinish, Trigger::Talk, 1005553, { rewards( 45 ) } );
  }
};

EXPOSE_SCRIPT( BanAma002 );
