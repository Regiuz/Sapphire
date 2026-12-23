#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Pecking Order
class GaiUsb907 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb907() : QuestRoute( 66466 )
  {
    step( 0, Trigger::Talk, 1006455, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 403 ).when( 1183 ).count( Counter::AL, 5 );
    step( SeqFinish, Trigger::Talk, 1006455, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb907 );
