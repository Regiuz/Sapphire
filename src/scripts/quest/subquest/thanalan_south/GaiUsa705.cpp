#include "quest/QuestRoute.h"

using namespace Sapphire;

// Wilred Wants You
class GaiUsa705 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa705() : QuestRoute( 66314 )
  {
    step( 0, Trigger::Talk, 1006226, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006228, { dialogue( 2 ) } )
      .ambush( 1, { 4279871, 4279874 } ).countDefeats( Counter::AL, 0 );
    step( 2, Trigger::Talk, 1006228, { dialogue( 3 ) } );
    step( SeqFinish, Trigger::Talk, 1006215, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa705 );
