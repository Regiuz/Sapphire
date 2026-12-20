#include "quest/QuestRoute.h"

using namespace Sapphire;

// Hungry Hungry Goobbues
class GaiUsb003 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb003() : QuestRoute( 66346 )
  {
    step( 0, Trigger::Talk, 1006264, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002034, { dialogue( 3 ) } ).interact( 41 ).ambush( 1, { 4291318 } );
    step( SeqFinish, Trigger::Talk, 1006264, { rewards( 14 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb003 );
