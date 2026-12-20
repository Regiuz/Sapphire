#include "quest/QuestRoute.h"

using namespace Sapphire;

// Stifled Screams
class ClsRog150 : public ScriptAPI::QuestRoute
{
public:
  ClsRog150() : QuestRoute( 65680 )
  {
    step( 0, Trigger::Talk, 1009943, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1009943, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1010199, { dialogue( 7 ) } );
    step( 3, Trigger::Talk, 2004861, { dialogue( 13 ) } ).interact( 11 );
    step( 4, Trigger::Talk, 1010218, { dialogue( 18 ) } );
    step( 5, Trigger::Talk, 1010218, { prompt( 19 ) } ).challenge( 91 );
    step( SeqFinish, Trigger::Talk, 1010218, { rewards( 22 ) } );
  }
};

EXPOSE_SCRIPT( ClsRog150 );
