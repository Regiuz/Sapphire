#include "quest/QuestRoute.h"

using namespace Sapphire;

// Desperate Times
class GaiUse302 : public ScriptAPI::QuestRoute
{
public:
  GaiUse302() : QuestRoute( 66979 )
  {
    step( 0, Trigger::Talk, 1008623, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008700, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1004576, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1001484, { dialogue( 4 ) } ).count( Counter::AL, 2, 1 );
    step( 3, Trigger::Talk, 1001605, { dialogue( 6 ) } ).count( Counter::AL, 2, 2 );
    step( 4, Trigger::Talk, 1006359, { dialogue( 9 ) } );
    step( 5, Trigger::Talk, 1009049, { dialogue( 10 ) } );
    step( SeqFinish, Trigger::Emote, 1009049, { rewards( 16 ) } ).when( 35 );
  }
};

EXPOSE_SCRIPT( GaiUse302 );
