#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Gland That Feeds You
class BanAma206 : public ScriptAPI::QuestRoute
{
public:
  BanAma206() : QuestRoute( 66773 )
  {
    step( 0, Trigger::Talk, 1005551, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003173 ).count( Counter::AL, 1, 1 ).interact( 1 ).give( Counter::DL, 3 );
    step( 1, Trigger::Talk, 2003174 ).count( Counter::AL, 1, 2 ).interact( 1 ).give( Counter::DL, 3 );
    step( 1, Trigger::Talk, 2003175 ).count( Counter::AL, 1, 3 ).interact( 1 ).give( Counter::DL, 3 );
    step( 1, Trigger::Talk, 2003176 ).count( Counter::AL, 1, 4 ).interact( 1 ).give( Counter::DL, 3 );
    step( 1, Trigger::Talk, 2003177 ).count( Counter::AL, 1, 5 ).interact( 1 ).give( Counter::DL, 3 );
    step( 2, Trigger::Talk, 2003181 ).interact( 1 ).count( Counter::AH, 3, 1 ).ambush( 9, { 4551428 } ).spend( Counter::DL ).collect( Counter::EH ).give( Counter::BL, 3 );
    step( 2, Trigger::Talk, 2003182 ).interact( 1 ).count( Counter::AH, 3, 2 ).ambush( 10, { 4551430 } ).spend( Counter::DL ).collect( Counter::EH ).give( Counter::BL, 3 );
    step( 2, Trigger::Talk, 2003183 ).interact( 1 ).count( Counter::AH, 3, 3 ).ambush( 11, { 4551433 } ).spend( Counter::DL ).collect( Counter::EH ).give( Counter::BL, 3 );
    step( 2, Trigger::Talk, 2003184 ).interact( 1 ).count( Counter::AH, 3, 4 ).ambush( 12, { 4551436 } ).spend( Counter::DL ).collect( Counter::EH ).give( Counter::BL, 3 );
    step( 2, Trigger::Talk, 2003185 ).interact( 1 ).count( Counter::AH, 3, 5 ).ambush( 13, { 4551438 } ).spend( Counter::DL ).collect( Counter::EH ).give( Counter::BL, 3 );
    step( 2, Trigger::Talk, 2003186 ).interact( 1 ).count( Counter::AH, 3, 6 ).ambush( 14, { 4551440 } ).spend( Counter::DL ).collect( Counter::EH ).give( Counter::BL, 3 );
    step( 3, Trigger::Talk, 1005838, { dialogue( 26, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 1005838 ).count( Counter::AL, 3, 1 ).spend( Counter::BL );
    step( 3, Trigger::Talk, 1005839, { dialogue( 28, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 1005839 ).count( Counter::AL, 3, 2 ).spend( Counter::BL );
    step( 3, Trigger::Talk, 1005840, { dialogue( 30, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 1005840 ).count( Counter::AL, 3, 3 ).spend( Counter::BL );
    step( SeqFinish, Trigger::Talk, 1005551, { rewards( 33 ) } );
  }
};

EXPOSE_SCRIPT( BanAma206 );
