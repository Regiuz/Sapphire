#include "quest/QuestRoute.h"

using namespace Sapphire;

// You Have Selected Regicide
class GaiUse116 : public ScriptAPI::QuestRoute
{
public:
  GaiUse116() : QuestRoute( 66726 )
  {
    step( 0, Trigger::Talk, 1000692, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008275, { dialogue( 2 ) } );
    step( 2, Trigger::Range, 4500856 );
    step( 3, Trigger::Talk, 1008276, { dialogue( 8 ) } );
    step( 4, Trigger::Range, 4500863 ).count( Counter::AL, 6, 1 ).ambush( 1, { 4515416 } );
    step( 4, Trigger::Range, 4500869 ).count( Counter::AL, 6, 2 );
    step( 4, Trigger::Range, 4500872 ).count( Counter::AL, 6, 3 ).ambush( 2, { 4515569, 4515570, 4515571 } );
    step( 4, Trigger::Range, 4500873 ).count( Counter::AL, 6, 4 ).ambush( 5, { 4515572, 4515578, 4515579 } );
    step( 4, Trigger::Range, 4500875 ).count( Counter::AL, 6, 5 ).ambush( 17, { 4515587, 4515588, 4515586 } );
    step( 4, Trigger::Range, 4500877 ).count( Counter::AL, 6, 6 ).ambush( 20, { 4515582, 4515580, 4515581 } );
    step( 5, Trigger::Talk, 1008277, { dialogue( 25 ) } );
    step( 6, Trigger::Talk, 2003046 ).interact( 19 );
    awaitDuty( 7 );
    step( 8, Trigger::Territory, 152, { dialogue( 32 ) } );
    step( SeqFinish, Trigger::Talk, 1007862, { rewards( 35 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse116 );
