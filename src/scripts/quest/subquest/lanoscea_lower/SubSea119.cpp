#include "quest/QuestRoute.h"

using namespace Sapphire;

// Forbidden Island
class SubSea119 : public ScriptAPI::QuestRoute
{
public:
  SubSea119() : QuestRoute( 65952 )
  {
    step( 0, Trigger::Talk, 1002446, { prompt( 0 ) } ).give( Counter::DL, 3 );
    step( 1, Trigger::UseItem, 2000772, { dialogue( 100 ) } )
      .ambush( 1, { 3782177, 3782179, 3782180, 3782187 } )
      .anyTarget().give( Counter::BH, 1 );
    step( 1, Trigger::UseItem, 2000773, { dialogue( 98 ) } )
      .ambush( 5, { 3782196, 3782197, 3782198, 3782209 } )
      .anyTarget().give( Counter::BH, 1 );
    step( 1, Trigger::UseItem, 2000774, { dialogue( 96 ) } )
      .ambush( 9, { 3782220, 3782386, 3782387, 3782389 } )
      .anyTarget().give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1002446, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( SubSea119 );
