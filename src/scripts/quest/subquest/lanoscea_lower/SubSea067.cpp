#include "quest/QuestRoute.h"

using namespace Sapphire;

// Bait and Swat
class SubSea067 : public ScriptAPI::QuestRoute
{
public:
  SubSea067() : QuestRoute( 66015 )
  {
    step( 0, Trigger::Talk, 1002571, { prompt( 0 ), dialogue( 90 ) } );
    step( 1, Trigger::Talk, 1002659, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1002571, { dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1002591, { dialogue( 4 ) } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1002221, { dialogue( 5 ) } ).give( Counter::BH, 1 );
    step( 5, Trigger::UseItem, 2001491, { dialogue( 6 ) } );
    step( 6, Trigger::Talk, 2001492 ).interact( 28 ).ambush( 1, { 4014788, 4014787, 4014786 } );
    step( 7, Trigger::Talk, 1002571, { dialogue( 12 ) } );
    step( SeqFinish, Trigger::Talk, 1000972, { rewards( 15 ) } );
  }
};

EXPOSE_SCRIPT( SubSea067 );
