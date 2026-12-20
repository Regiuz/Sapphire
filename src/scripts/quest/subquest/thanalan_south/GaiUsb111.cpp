#include "quest/QuestRoute.h"

using namespace Sapphire;

// U Don't Know Me
class GaiUsb111 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb111() : QuestRoute( 66366 )
  {
    step( 0, Trigger::Talk, 1006288, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006287, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006737, { dialogue( 3 ) } ).give( Counter::BH, 3 );
    step( 3, Trigger::Capture, 2268 ).count( Counter::BL, 3 ).give( Counter::BL, 3 );
    step( 4, Trigger::Talk, 1006737, { prompt( 5 ), dialogue( 6 ) } );
    step( SeqFinish, Trigger::Talk, 1006287, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb111 );
