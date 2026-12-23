#include "quest/QuestRoute.h"

using namespace Sapphire;

// Put a Shhhock in It
class BanSah206 : public ScriptAPI::QuestRoute
{
public:
  BanSah206() : QuestRoute( 66931 )
  {
    step( 0, Trigger::Talk, 1005939, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::DH, 5 );
    step( 1, Trigger::Talk, 2003821, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003821 ).count( Counter::AH, 5, 1 ).spend( Counter::DH ).ambush( 9, { 4631094 } );
    step( 1, Trigger::Talk, 2003822, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003822 ).count( Counter::AH, 5, 2 ).spend( Counter::DH ).ambush( 10, { 4631096 } );
    step( 1, Trigger::Talk, 2003823, { dialogue( 10, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003823 ).count( Counter::AH, 5, 3 ).spend( Counter::DH ).ambush( 11, { 4631097 } );
    step( 1, Trigger::Talk, 2003824, { dialogue( 14, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003824 ).count( Counter::AH, 5, 4 ).spend( Counter::DH ).ambush( 12, { 4631099 } );
    step( 1, Trigger::Talk, 2003825, { dialogue( 18, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003825 ).count( Counter::AH, 5, 5 ).spend( Counter::DH ).ambush( 13, { 4631133 } );
    step( SeqFinish, Trigger::Talk, 1005939, { rewards( 23 ) } );
  }
};

EXPOSE_SCRIPT( BanSah206 );
