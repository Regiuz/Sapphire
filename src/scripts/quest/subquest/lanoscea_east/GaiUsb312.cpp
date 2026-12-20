#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Stench of Danger
class GaiUsb312 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb312() : QuestRoute( 66389 )
  {
    step( 0, Trigger::Talk, 1006271, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Range, 4293329, { dialogue( 2 ) } ).ambush( 1, { 4293341, 4293342, 4293343 } );
    step( 2, Trigger::Talk, 1007563 ).interact( 1 );
    step( SeqFinish, Trigger::Talk, 1006271, { rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb312 );
