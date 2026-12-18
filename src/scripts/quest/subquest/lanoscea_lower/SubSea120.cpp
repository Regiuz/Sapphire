#include "quest/QuestRoute.h"

using namespace Sapphire;

// Say It with Flowers
class SubSea120 : public ScriptAPI::QuestRoute
{
public:
  SubSea120() : QuestRoute( 65953 )
  {
    step( 0, Trigger::Talk, 1002445, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 2000775 )
      .interact( 32 )
      .ambush( 1, { 3818788, 3818789 } )
      .anyTarget().give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2000776 )
      .interact( 32 )
      .ambush( 3, { 3818790, 3818791 } )
      .anyTarget().give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2000777 )
      .interact( 32 )
      .ambush( 5, { 3818792, 3818793 } )
      .anyTarget().give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1002237, { prompt( 28 ), rewards( 29 ) } );
  }
};

EXPOSE_SCRIPT( SubSea120 );
