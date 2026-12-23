#include "quest/QuestRoute.h"

using namespace Sapphire;

// Hold for Customer Support
class GaiUsb810 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb810() : QuestRoute( 66455 )
  {
    step( 0, Trigger::Talk, 1001679, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1006438, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb810 );
