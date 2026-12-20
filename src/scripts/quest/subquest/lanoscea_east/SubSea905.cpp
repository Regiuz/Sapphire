#include "quest/QuestRoute.h"

using namespace Sapphire;

// Leves of Wineport
class SubSea905 : public ScriptAPI::QuestRoute
{
public:
  SubSea905() : QuestRoute( 65550 )
  {
    step( 0, Trigger::Talk, 1002367, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1002367, { dialogue( 3 ) } ).waitForTrial();
    step( SeqFinish, Trigger::Talk, 1002367, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubSea905 );
