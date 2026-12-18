#include "quest/QuestRoute.h"

using namespace Sapphire;

// Leves of Costa del Sol
class SubSea904 : public ScriptAPI::QuestRoute
{
public:
  SubSea904() : QuestRoute( 66232 )
  {
    step( 0, Trigger::Talk, 1004344, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1004344, { dialogue( 3 ) } ).waitForTrial();
    step( SeqFinish, Trigger::Talk, 1004344, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubSea904 );
