#include "quest/QuestRoute.h"

using namespace Sapphire;

// Market for Death
class ClsRog300 : public ScriptAPI::QuestRoute
{
public:
  ClsRog300() : QuestRoute( 65690 )
  {
    step( 0, Trigger::Talk, 1009943, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Range, 5110339 ).ambush( 1, { 5110345, 5110346, 5110348, 5110349, 5110352 } );
    step( 2, Trigger::Talk, 2004916, { dialogue( 19 ) } ).interact( 35 );
    step( 3, Trigger::Talk, 1010261, { dialogue( 27 ) } );
    step( 4, Trigger::Talk, 1010267, { dialogue( 36 ) } );
    step( SeqFinish, Trigger::Talk, 1009943, { rewards( 44 ) } );
  }
};

EXPOSE_SCRIPT( ClsRog300 );
