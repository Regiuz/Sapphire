#include "quest/QuestRoute.h"

using namespace Sapphire;

// Papa Do Preach
class GaiUsb703 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb703() : QuestRoute( 66434 )
  {
    step( 0, Trigger::Talk, 1006397, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006398, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006399, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 2002124 ).interact( 1 ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1006398, { prompt( 7 ), dialogue( 8 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006397, { prompt( 9 ), rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb703 );
