#include "quest/QuestRoute.h"

using namespace Sapphire;

// Up in Shhhmoke
class BanSah304 : public ScriptAPI::QuestRoute
{
public:
  BanSah304() : QuestRoute( 66939 )
  {
    step( 0, Trigger::Talk, 1005940, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CL, 4 );
    step( 1, Trigger::Talk, 2003856, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003856 ).count( Counter::AH, 4, 1 ).spend( Counter::CL ).ambush( 1, { 4632677, 4632678 } );
    step( 1, Trigger::Talk, 2003857, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003857 ).count( Counter::AH, 4, 2 ).spend( Counter::CL ).ambush( 3, { 4632682, 4632683 } );
    step( 1, Trigger::Talk, 2003858, { dialogue( 14, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003858 ).count( Counter::AH, 4, 3 ).spend( Counter::CL ).ambush( 5, { 4632686, 4632688 } );
    step( 1, Trigger::Talk, 2003859, { dialogue( 20, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003859 ).count( Counter::AH, 4, 4 ).spend( Counter::CL ).ambush( 7, { 4632689, 4632690 } );
    step( SeqFinish, Trigger::Talk, 1005940, { rewards( 29 ) } );
  }
};

EXPOSE_SCRIPT( BanSah304 );
