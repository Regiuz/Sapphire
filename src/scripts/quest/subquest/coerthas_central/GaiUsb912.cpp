#include "quest/QuestRoute.h"

using namespace Sapphire;

// Love's Hard Labor
class GaiUsb912 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb912() : QuestRoute( 66471 )
  {
    step( 0, Trigger::Talk, 1006698, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006477, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2002165 ).interact( 1 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006698, { prompt( 6 ), rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb912 );
