#include "quest/QuestRoute.h"

using namespace Sapphire;

// Brain Buster
class BanKob209 : public ScriptAPI::QuestRoute
{
public:
  BanKob209() : QuestRoute( 66879 )
  {
    step( 0, Trigger::Talk, 1005929, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008781, { dialogue( 2 ) } ).count( Counter::AH, 6, 1 ).ambush( 9, { 4627414 } );
    step( 1, Trigger::Talk, 1008782, { dialogue( 3 ) } ).count( Counter::AH, 6, 2 ).ambush( 10, { 4627415 } );
    step( 1, Trigger::Talk, 1008783, { dialogue( 4 ) } ).count( Counter::AH, 6, 3 ).ambush( 11, { 4627416 } );
    step( 1, Trigger::Talk, 1008784, { dialogue( 5 ) } ).count( Counter::AH, 6, 4 ).ambush( 12, { 4627417 } );
    step( 1, Trigger::Talk, 1008785, { dialogue( 6 ) } ).count( Counter::AH, 6, 5 ).ambush( 13, { 4627418 } );
    step( 1, Trigger::Talk, 1008786, { dialogue( 7 ) } ).count( Counter::AH, 6, 6 ).ambush( 14, { 4627419 } );
    step( SeqFinish, Trigger::Talk, 1005929, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( BanKob209 );
