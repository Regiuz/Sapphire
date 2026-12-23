#include "quest/QuestRoute.h"

using namespace Sapphire;

// White Mischief
class GaiUsb609 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb609() : QuestRoute( 66427 )
  {
    step( 0, Trigger::Talk, 1006385, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002112, { dialogue( 3 ) } ).interact( 10 ).ambush( 1, { 4290140 } );
    step( SeqFinish, Trigger::Talk, 1006385, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb609 );
