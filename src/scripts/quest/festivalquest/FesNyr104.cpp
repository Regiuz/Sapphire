#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sleepless in the Swaddle
class FesNyr104 : public ScriptAPI::QuestRoute
{
public:
  FesNyr104() : QuestRoute( 65826 )
  {
    step( 0, Trigger::Talk, 1010715, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010718, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1010721, { dialogue( 4 ) } );
    step( 3, Trigger::Emote, 2005001, { dialogue( 10 ) } ).when( 6 );
    step( 4, Trigger::Emote, 1010721, { dialogue( 18 ) } ).when( 6 );
    step( SeqFinish, Trigger::Talk, 1010718, { rewards( 24 ) } );
  }
};

EXPOSE_SCRIPT( FesNyr104 );
