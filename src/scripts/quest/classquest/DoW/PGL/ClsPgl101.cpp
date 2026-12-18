#include "quest/QuestRoute.h"

using namespace Sapphire;

// Burning Up the Quarter Malm
class ClsPgl101 : public ScriptAPI::QuestRoute
{
public:
  ClsPgl101() : QuestRoute( 66234 )
  {
    step( 0, Trigger::Talk, 1003817, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Hit, 2001798 ).when( 53 ).count( Counter::AH, 5, 1 );
    step( 1, Trigger::Hit, 2001799 ).when( 53 ).count( Counter::AH, 5, 2 );
    step( 1, Trigger::Hit, 2001800 ).when( 53 ).count( Counter::AH, 5, 3 );
    step( 1, Trigger::Hit, 2001801 ).when( 53 ).count( Counter::AH, 5, 4 );
    step( 1, Trigger::Hit, 2001802 ).when( 53 ).count( Counter::AH, 5, 5 );
    step( 2, Trigger::Talk, 1003817, { dialogue( 29 ) } );
    step( 3, Trigger::Hit, 771 ).when( 56 ).count( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1003817, { rewards( 48 ) } );
  }
};

EXPOSE_SCRIPT( ClsPgl101 );
