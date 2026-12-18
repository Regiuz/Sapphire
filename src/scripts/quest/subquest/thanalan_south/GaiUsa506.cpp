#include "quest/QuestRoute.h"

using namespace Sapphire;

// Bad Blood
class GaiUsa506 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa506() : QuestRoute( 66294 )
  {
    step( 0, Trigger::Talk, 1006211, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CH, 1 );
    step( 1, Trigger::Talk, 1006212, { prompt( 2 ), dialogue( 3 ) } )
      .count( Counter::AH, 3, 1 )
      .give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 1006213, { prompt( 4 ), dialogue( 5 ) } )
      .count( Counter::AH, 3, 2 )
      .give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 1006214, { prompt( 6 ), dialogue( 7 ) } )
      .count( Counter::AH, 3, 3 )
      .give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1006211, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa506 );
