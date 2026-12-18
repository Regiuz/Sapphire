#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Small-scale Operation
class GaiUse205 : public ScriptAPI::QuestRoute
{
public:
  GaiUse205() : QuestRoute( 66885 )
  {
    step( 0, Trigger::Talk, 1008623, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008626, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2003564 ).interact( 17 );
    step( 3, Trigger::Talk, 1008626, { prompt( 7 ), dialogue( 8 ) } );
    step( 4, Trigger::Talk, 2003565 ).interact( 17 ).count( Counter::AL, 4, 1 );
    step( 4, Trigger::Talk, 2003566 ).interact( 17 ).count( Counter::AL, 4, 2 );
    step( 4, Trigger::Talk, 2003567 ).interact( 17 ).count( Counter::AL, 4, 3 );
    step( 4, Trigger::Talk, 2003568 ).interact( 17 ).count( Counter::AL, 4, 4 );
    step( SeqFinish, Trigger::Talk, 1008626, { prompt( 18 ), rewards( 19 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse205 );
