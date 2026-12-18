#include "quest/QuestRoute.h"

using namespace Sapphire;

// Beetle Juice
class SubSea071 : public ScriptAPI::QuestRoute
{
public:
  SubSea071() : QuestRoute( 66019 )
  {
    step( 0, Trigger::Talk, 1002659, { prompt( 0 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::UseItem, 2001488, { dialogue( 3, NONE ) } )
      .ambush( 1, { 4031959, 4031960, 4203868 } )
      .give( Counter::BH, 3 )
      .give( Counter::BL, 3 );
    step( SeqFinish, Trigger::Talk, 1002659, { prompt( 5 ), rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubSea071 );
