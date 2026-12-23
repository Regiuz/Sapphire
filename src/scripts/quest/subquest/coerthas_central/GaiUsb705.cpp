#include "quest/QuestRoute.h"

using namespace Sapphire;

// Don't Light My Fire
class GaiUsb705 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb705() : QuestRoute( 66436 )
  {
    step( 0, Trigger::Talk, 1006400, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 45 ).when( 2918 ).count( Counter::AL, 4 );
    step( SeqFinish, Trigger::Talk, 1006400, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb705 );
