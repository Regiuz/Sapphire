#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sleepless in the Stable
class FesNyr103 : public ScriptAPI::QuestRoute
{
public:
  FesNyr103() : QuestRoute( 65825 )
  {
    step( 0, Trigger::Talk, 1010715, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010716, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1010719, { dialogue( 4 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2005000, { prompt( 9 ) } ).interact( 8 ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1010719, { prompt( 16 ) } );
    step( 5, Trigger::Emote, 1010720, { dialogue( 20 ) } ).when( 6 );
    step( 6, Trigger::Talk, 1000470, { dialogue( 24 ) } );
    step( 7, Trigger::Talk, 1010719, { prompt( 30 ) } );
    step( SeqFinish, Trigger::Talk, 1010716, { prompt( 18 ), rewards( 45 ) } );
  }
};

EXPOSE_SCRIPT( FesNyr103 );
