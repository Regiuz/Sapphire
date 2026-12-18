#include "quest/QuestRoute.h"

using namespace Sapphire;

// You're Gonna Carry That
class GaiUse112 : public ScriptAPI::QuestRoute
{
public:
  GaiUse112() : QuestRoute( 66722 )
  {
    step( 0, Trigger::Talk, 1006530, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007722, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2002850 ).interact( 32 ).count( Counter::AL, 4, 1 );
    step( 2, Trigger::Talk, 2002851 ).interact( 32 ).count( Counter::AL, 4, 2 );
    step( 2, Trigger::Talk, 2002852 ).interact( 32 ).count( Counter::AL, 4, 3 );
    step( 2, Trigger::Talk, 2002853 ).interact( 32 ).count( Counter::AL, 4, 4 );
    step( SeqFinish, Trigger::Talk, 1003785, { prompt( 13 ), rewards( 14 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse112 );
