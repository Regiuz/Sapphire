#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Intercession of Saints
class GaiUse404 : public ScriptAPI::QuestRoute
{
public:
  GaiUse404() : QuestRoute( 65593 )
  {
    step( 0, Trigger::Talk, 1009976, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006384, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1009979, { dialogue( 7 ) } );
    step( 3, Trigger::Talk, 1009982, { dialogue( 16 ) } );
    step( SeqFinish, Trigger::Talk, 1009977, { rewards( 27 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse404 );
