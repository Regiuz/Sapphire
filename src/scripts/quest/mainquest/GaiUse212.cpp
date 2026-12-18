#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Sea Rises
class GaiUse212 : public ScriptAPI::QuestRoute
{
public:
  GaiUse212() : QuestRoute( 66892 )
  {
    step( 0, Trigger::Talk, 1008542, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1001029, { prompt( 4 ) } ).travel( 198, 4628787, true );
    step( 1, Trigger::Talk, 1002694, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1006614, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse212 );
