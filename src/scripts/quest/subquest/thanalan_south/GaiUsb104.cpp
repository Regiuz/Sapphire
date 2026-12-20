#include "quest/QuestRoute.h"

using namespace Sapphire;

// Fetch the Freshman
class GaiUsb104 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb104() : QuestRoute( 66359 )
  {
    step( 0, Trigger::Talk, 1006287, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006289, { dialogue( 4 ) } ).ambush( 1, { 4293202, 4293203 } ).guardedBy( 4293204 ).interact( 35 );
    step( SeqFinish, Trigger::Talk, 1006287, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb104 );
