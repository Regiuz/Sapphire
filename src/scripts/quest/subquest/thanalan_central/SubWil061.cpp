#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Tasting of the Shrews
class SubWil061 : public ScriptAPI::QuestRoute
{
public:
  SubWil061() : QuestRoute( 65840 )
  {
    step( 0, Trigger::Talk, 1001460, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 2000741 )
      .interact( 6 )
      .count( Counter::AH, 2, 1 )
      .ambush( 1, { 3708948 } )
      .give( Counter::BH, 2 );
    step( 1, Trigger::Talk, 2000742 )
      .interact( 6 )
      .count( Counter::AH, 2, 2 )
      .ambush( 2, { 3708949 } )
      .give( Counter::BH, 2 );
    step( SeqFinish, Trigger::Talk, 1001460, { prompt( 13 ), rewards( 14 ) } );
  }
};

EXPOSE_SCRIPT( SubWil061 );
