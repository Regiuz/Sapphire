#include "quest/QuestRoute.h"

using namespace Sapphire;

// Search and Seizure
class SubWil038 : public ScriptAPI::QuestRoute
{
public:
  SubWil038() : QuestRoute( 65766 )
  {
    step( 0, Trigger::Talk, 1002014, { prompt( 0 ), dialogue( 90 ) } );
    step( 1, Trigger::Talk, 2001456 )
      .interact( 31 )
      .count( Counter::AH, 4, 1 )
      .ambush( 1, { 4086831 } )
      .give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001457 )
      .interact( 31 )
      .count( Counter::AH, 4, 2 )
      .ambush( 2, { 4086832 } )
      .give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001458 )
      .interact( 31 )
      .count( Counter::AH, 4, 3 )
      .ambush( 3, { 4086833 } )
      .give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2001459 )
      .interact( 31 )
      .count( Counter::AH, 4, 4 )
      .ambush( 4, { 4086834 } )
      .give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1003685, { prompt( 15 ), dialogue( 16 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1002014, { dialogue( 17 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1001353, { prompt( 18 ), rewards( 19 ) } );
  }
};

EXPOSE_SCRIPT( SubWil038 );
