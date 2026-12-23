#include "quest/QuestRoute.h"

using namespace Sapphire;

// Passing the Smell Test
class GaiUsc509 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc509() : QuestRoute( 66533 )
  {
    step( 0, Trigger::Talk, 1006542, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 140 ).when( 237 ).count( Counter::AL, 3 );
    step( 2, Trigger::Talk, 1006542, { dialogue( 2 ) } );
    step( 3, Trigger::Talk, 2002213, { dialogue( 4 ) } ).interact( 12 ).ambush( 1, { 4299894 } );
    step( SeqFinish, Trigger::Talk, 1006542, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc509 );
