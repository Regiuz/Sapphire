#include "quest/QuestRoute.h"

using namespace Sapphire;

// In the Sylphlands, Treasure Hunts You
class BanSyl208 : public ScriptAPI::QuestRoute
{
public:
  BanSyl208() : QuestRoute( 66810 )
  {
    step( 0, Trigger::Talk, 1005562, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::EH, 3 );
    step( 1, Trigger::UseItem, 2003491 ).count( Counter::AH, 3, 1 ).spend( Counter::EH ).ambush( 9, { 4551423 } );
    step( 1, Trigger::UseItem, 2003492 ).count( Counter::AH, 3, 2 ).spend( Counter::EH ).ambush( 10, { 4551425 } );
    step( 1, Trigger::UseItem, 2003493 ).count( Counter::AH, 3, 3 ).spend( Counter::EH ).ambush( 11, { 4551422 } );
    step( 1, Trigger::UseItem, 2003494 ).count( Counter::AH, 3, 4 ).spend( Counter::EH ).ambush( 12, { 4551426 } );
    step( 1, Trigger::UseItem, 2003040 ).count( Counter::AH, 3, 5 ).spend( Counter::EH ).ambush( 13, { 4551431 } );
    step( 1, Trigger::UseItem, 2003041 ).count( Counter::AH, 3, 6 ).spend( Counter::EH ).ambush( 14, { 4551435 } );
    step( 1, Trigger::UseItem, 2003042 ).count( Counter::AH, 3, 7 ).spend( Counter::EH ).ambush( 15, { 4551443 } );
    step( SeqFinish, Trigger::Talk, 1005562, { rewards( 17 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl208 );
