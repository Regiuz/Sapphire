#include "quest/QuestRoute.h"

using namespace Sapphire;

// Speak Softly to Me
class GaiUsb606 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb606() : QuestRoute( 66424 )
  {
    step( 0, Trigger::Talk, 1006381, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002604, { dialogue( 2 ) } );
    step( 2, Trigger::Emote, 2002604, { dialogue( 4 ) } ).when( 34 );
    step( 3, Trigger::Emote, 2002604, { dialogue( 8 ) } ).when( 35 );
    step( 4, Trigger::Emote, 2002604, { dialogue( 12 ) } ).when( 6 );
    step( 5, Trigger::Emote, 2002604, { dialogue( 16 ) } ).when( 46 );
    step( 6, Trigger::Emote, 2002604, { dialogue( 20 ) } ).when( 15 );
    step( SeqFinish, Trigger::Talk, 1006381, { rewards( 23 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb606 );
