#include "quest/QuestRoute.h"

using namespace Sapphire;

// Over the Rails
class ClsAcn150 : public ScriptAPI::QuestRoute
{
public:
  ClsAcn150() : QuestRoute( 65994 )
  {
    step( 0, Trigger::Talk, 1000909, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005208, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1005211, { dialogue( 5 ) } );
    step( 3, Trigger::Talk, 1005211, { dialogue( 13 ) } ).ambush( 1, { 4261265, 4261272 } );
    step( 4, Trigger::Talk, 2002009, { prompt( 19 ) } ).interact( 1 ).challenge( 51 );
    step( SeqFinish, Trigger::Talk, 1000909, { rewards( 26 ) } );
  }
};

EXPOSE_SCRIPT( ClsAcn150 );
