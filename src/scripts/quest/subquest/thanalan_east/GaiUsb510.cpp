#include "quest/QuestRoute.h"

using namespace Sapphire;

// Mr. Slipshod and Ms. Uptight
class GaiUsb510 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb510() : QuestRoute( 66415 )
  {
    step( 0, Trigger::Talk, 1006363, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006364, { dialogue( 4 ) } ).ambush( 1, { 4296835, 4296837 } ).guardedBy( 4296808 ).interact( 35 );
    step( SeqFinish, Trigger::Talk, 1006363, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb510 );
