#include "quest/QuestRoute.h"

using namespace Sapphire;

// Heat of the Moment
class GaiUsb108 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb108() : QuestRoute( 66363 )
  {
    step( 0, Trigger::Talk, 1006295, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002048 ).interact( 15 ).count( Counter::AH, 3, 1 );
    step( 1, Trigger::Talk, 2002047, { dialogue( 5 ) } ).interact( 2 ).count( Counter::AH, 3, 2 ).ambush( 1, { 4334161 } );
    step( 1, Trigger::Talk, 2002049, { dialogue( 7 ) } ).interact( 2 ).count( Counter::AH, 3, 3 ).ambush( 2, { 4334162 } );
    step( 2, Trigger::Talk, 1006295, { dialogue( 8 ) } );
    step( 3, Trigger::Kill, 17 ).when( 132 ).count( Counter::AL, 4 );
    step( SeqFinish, Trigger::Talk, 1006295, { rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb108 );
