#include "quest/QuestRoute.h"

using namespace Sapphire;

// Skullduggery
class BanSah110 : public ScriptAPI::QuestRoute
{
public:
  BanSah110() : QuestRoute( 66924 )
  {
    step( 0, Trigger::Talk, 1005938, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008793, { dialogue( 2 ) } ).count( Counter::AH, 2, 1 ).ambush( 9, { 4628513 } );
    step( 1, Trigger::Talk, 1008794, { dialogue( 4 ) } ).count( Counter::AH, 2, 2 ).ambush( 10, { 4628514 } );
    step( 1, Trigger::Talk, 1008795, { dialogue( 6 ) } ).count( Counter::AH, 2, 3 ).ambush( 11, { 4628515 } );
    step( 1, Trigger::Talk, 1008796, { dialogue( 8 ) } ).count( Counter::AH, 2, 4 ).ambush( 12, { 4628516 } );
    step( SeqFinish, Trigger::Talk, 1005938, { rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( BanSah110 );
