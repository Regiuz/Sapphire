#include "quest/QuestRoute.h"

using namespace Sapphire;

// Nothing Sacred
class BanAma307 : public ScriptAPI::QuestRoute
{
public:
  BanAma307() : QuestRoute( 66784 )
  {
    step( 0, Trigger::Talk, 1005552, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::DL, 5 );
    step( 1, Trigger::Talk, 2003205, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003205 ).count( Counter::AH, 5, 1 ).spend( Counter::DL ).ambush( 9, { 4551960 } );
    step( 1, Trigger::Talk, 2003206, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003206 ).count( Counter::AH, 5, 2 ).spend( Counter::DL ).ambush( 10, { 4551963 } );
    step( 1, Trigger::Talk, 2003207, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003207 ).count( Counter::AH, 5, 3 ).spend( Counter::DL ).ambush( 11, { 4551964 } );
    step( 1, Trigger::Talk, 2003208, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003208 ).count( Counter::AH, 5, 4 ).spend( Counter::DL ).ambush( 12, { 4551967 } );
    step( 1, Trigger::Talk, 2003209, { dialogue( 10, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003209 ).count( Counter::AH, 5, 5 ).spend( Counter::DL ).ambush( 13, { 4551970 } );
    step( 1, Trigger::Talk, 2003210, { dialogue( 12, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003210 ).count( Counter::AH, 5, 6 ).spend( Counter::DL ).ambush( 14, { 4551972 } );
    step( SeqFinish, Trigger::Talk, 1005552, { rewards( 15 ) } );
  }
};

EXPOSE_SCRIPT( BanAma307 );
