#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Nap Before Drowning
class BanSah208 : public ScriptAPI::QuestRoute
{
public:
  BanSah208() : QuestRoute( 66933 )
  {
    step( 0, Trigger::Talk, 1005939, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CL, 4 );
    step( 1, Trigger::Talk, 2003828, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003828 ).count( Counter::AH, 4, 1 ).spend( Counter::CL ).ambush( 9, { 4630974 } );
    step( 1, Trigger::Talk, 2003829, { dialogue( 7, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003829 ).count( Counter::AH, 4, 2 ).spend( Counter::CL ).ambush( 10, { 4630976 } );
    step( 1, Trigger::Talk, 2003830, { dialogue( 12, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003830 ).count( Counter::AH, 4, 3 ).spend( Counter::CL ).ambush( 11, { 4630977 } );
    step( 1, Trigger::Talk, 2003831, { dialogue( 17, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003831 ).count( Counter::AH, 4, 4 ).spend( Counter::CL ).ambush( 12, { 4630978 } );
    step( SeqFinish, Trigger::Talk, 1005939, { rewards( 23 ) } );
  }
};

EXPOSE_SCRIPT( BanSah208 );
