#include "quest/QuestRoute.h"

using namespace Sapphire;

// Opportunity Knocks
class GaiUsb902 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb902() : QuestRoute( 66461 )
  {
    step( 0, Trigger::Talk, 1006445, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 395 ).when( 784 ).count( Counter::AL, 5 );
    step( SeqFinish, Trigger::Talk, 1006446, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb902 );
