#include "quest/QuestRoute.h"

using namespace Sapphire;

// When Yugiri Met the Fraternity
class GaiUse218 : public ScriptAPI::QuestRoute
{
public:
  GaiUse218() : QuestRoute( 66898 )
  {
    step( 0, Trigger::Talk, 1001029, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1008694, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse218 );
