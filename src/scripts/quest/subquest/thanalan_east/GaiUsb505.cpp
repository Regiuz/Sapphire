#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Voyage of the Goobbue
class GaiUsb505 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb505() : QuestRoute( 66410 )
  {
    step( 0, Trigger::Talk, 1006360, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002101, { dialogue( 3 ) } ).interact( 1 ).ambush( 1, { 4296761, 4296763, 4296764 } );
    step( SeqFinish, Trigger::Talk, 1006360, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb505 );
