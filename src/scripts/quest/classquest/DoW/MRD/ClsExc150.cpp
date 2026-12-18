#include "quest/QuestRoute.h"

using namespace Sapphire;

// Brutal Strength
class ClsExc150 : public ScriptAPI::QuestRoute
{
public:
  ClsExc150() : QuestRoute( 65852 )
  {
    step( 0, Trigger::Talk, 1000927, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1002110, { dialogue( 1 ) } );
    step( 2, Trigger::Talk, 2000288 ).interact( 30 ).ambush( 1, { 3633691 } );
    step( 3, Trigger::Talk, 1000927, { dialogue( 3 ) } );
    step( 4, Trigger::Talk, 1002111, { dialogue( 4 ) } );
    step( 5, Trigger::Hit, 2001486, { dialogue( 9 ) } ).when( 39 );
    step( 6, Trigger::Talk, 1002111, { dialogue( 10 ) } );
    step( SeqFinish, Trigger::Talk, 1000927, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( ClsExc150 );
