#include "quest/QuestRoute.h"

using namespace Sapphire;

// Burn Before Reading
class GaiUsb807 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb807() : QuestRoute( 66452 )
  {
    step( 0, Trigger::Talk, 1006433, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002152 ).interact( 1 ).ambush( 1, { 4293186 } ).guardedBy( 4334543 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006433, { prompt( 7 ), rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb807 );
