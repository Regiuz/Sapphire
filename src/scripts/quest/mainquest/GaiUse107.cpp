#include "quest/QuestRoute.h"

using namespace Sapphire;

// Better Late than Sever
class GaiUse107 : public ScriptAPI::QuestRoute
{
public:
  GaiUse107() : QuestRoute( 66717 )
  {
    step( 0, Trigger::Talk, 1006544, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007741, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1007742, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1007746, { dialogue( 11 ) } ).count( Counter::AL, 5, 1 );
    step( 3, Trigger::Talk, 1007747, { dialogue( 13 ) } ).count( Counter::AL, 5, 2 );
    step( 3, Trigger::Talk, 2002844 ).interact( 35 ).count( Counter::AL, 5, 3 );
    step( 3, Trigger::Talk, 2002845 ).interact( 35 ).count( Counter::AL, 5, 4 );
    step( 3, Trigger::Talk, 2002846 ).interact( 35 ).count( Counter::AL, 5, 5 );
    step( 4, Trigger::Talk, 1007748, { dialogue( 25 ) } );
    step( SeqFinish, Trigger::Talk, 1006544, { rewards( 34 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse107 );
