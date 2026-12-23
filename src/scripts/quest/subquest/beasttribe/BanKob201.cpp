#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ambushing the Assessors
class BanKob201 : public ScriptAPI::QuestRoute
{
public:
  BanKob201() : QuestRoute( 66871 )
  {
    step( 0, Trigger::Talk, 1005929, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003779, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003779 ).count( Counter::AL, 3, 1 ).ambush( 1, { 4630275, 4630277, 4630278 } );
    step( 1, Trigger::Talk, 2003780, { dialogue( 10, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003780 ).count( Counter::AL, 3, 2 ).ambush( 4, { 4630280, 4630283 } );
    step( 1, Trigger::Talk, 2003781, { dialogue( 16, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003781 ).count( Counter::AL, 3, 3 ).ambush( 6, { 4630287, 4630288 } );
    step( 1, Trigger::Talk, 2003782, { dialogue( 22, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003782 ).count( Counter::AL, 3, 4 ).ambush( 8, { 4630289 } );
    step( 1, Trigger::Talk, 2003783, { dialogue( 26, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003783 ).count( Counter::AL, 3, 5 ).ambush( 17, { 4630291 } );
    step( SeqFinish, Trigger::Talk, 1005929, { rewards( 31 ) } );
  }
};

EXPOSE_SCRIPT( BanKob201 );
