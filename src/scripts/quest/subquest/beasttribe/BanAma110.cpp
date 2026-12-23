#include "quest/QuestRoute.h"

using namespace Sapphire;

// Blitzing the Beacons
class BanAma110 : public ScriptAPI::QuestRoute
{
public:
  BanAma110() : QuestRoute( 66767 )
  {
    step( 0, Trigger::Talk, 1005550, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 2452 ).when( 1390 ).count( Counter::AL, 2 );
    step( SeqFinish, Trigger::Talk, 1005550, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( BanAma110 );
