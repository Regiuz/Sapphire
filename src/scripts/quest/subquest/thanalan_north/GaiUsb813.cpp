#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Ceruleum Must Flow
class GaiUsb813 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb813() : QuestRoute( 66458 )
  {
    step( 0, Trigger::Talk, 1006438, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1001679, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb813 );
