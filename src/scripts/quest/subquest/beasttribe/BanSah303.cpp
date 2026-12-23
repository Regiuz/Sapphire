#include "quest/QuestRoute.h"

using namespace Sapphire;

// An Enthralling Engagement
class BanSah303 : public ScriptAPI::QuestRoute
{
public:
  BanSah303() : QuestRoute( 66938 )
  {
    step( 0, Trigger::Talk, 1005940, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008808 ).count( Counter::AH, 5, 1 ).ambush( 9, { 4629358 } );
    step( 1, Trigger::Talk, 1008809 ).count( Counter::AH, 5, 2 ).ambush( 10, { 4629359 } );
    step( 1, Trigger::Talk, 1008810 ).count( Counter::AH, 5, 3 ).ambush( 11, { 4629360 } );
    step( 1, Trigger::Talk, 1008811 ).count( Counter::AH, 5, 4 ).ambush( 12, { 4629361 } );
    step( 1, Trigger::Talk, 1008812 ).count( Counter::AH, 5, 5 ).ambush( 13, { 4629362 } );
    step( SeqFinish, Trigger::Talk, 1005940, { rewards( 15 ) } );
  }
};

EXPOSE_SCRIPT( BanSah303 );
