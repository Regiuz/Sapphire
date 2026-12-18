#include "quest/QuestRoute.h"

using namespace Sapphire;

// Shock and Awe
class GaiUse303 : public ScriptAPI::QuestRoute
{
public:
  GaiUse303() : QuestRoute( 66980 )
  {
    step( 0, Trigger::Talk, 1009049, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009050, { dialogue( 2 ) } ).ambush( 1, { 4841637, 4841638, 4841640, 4841641, 4841642, 4841643, 4841644 } );
    step( 2, Trigger::Talk, 1009050, { dialogue( 15 ) } );
    step( 3, Trigger::Talk, 1009049, { dialogue( 21 ) } );
    step( 4, Trigger::Talk, 1009055, { dialogue( 27 ) } );
    step( SeqFinish, Trigger::Talk, 1004576, { rewards( 28 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse303 );
