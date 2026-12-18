#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Wyrm's Roar
class GaiUse603 : public ScriptAPI::QuestRoute
{
public:
  GaiUse603() : QuestRoute( 65908 )
  {
    step( 0, Trigger::Talk, 1010951, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006384, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1007603, { prompt( 5 ) } ).travel( 395, 5036036, true );
    step( 2, Trigger::Talk, 1009974, { dialogue( 4, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
    step( SeqFinish, Trigger::Talk, 1007603, { prompt( 9 ) } ).travel( 395, 5036036, true );
    step( SeqFinish, Trigger::Talk, 1010953, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse603 );
