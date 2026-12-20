#include "quest/QuestRoute.h"

using namespace Sapphire;

// Cold Reception
class GaiUsb602 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb602() : QuestRoute( 66420 )
  {
    step( 0, Trigger::Talk, 1006371, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1006372, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb602 );
