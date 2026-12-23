#include "quest/QuestRoute.h"

using namespace Sapphire;

// I Burn for You
class FesHlw003 : public ScriptAPI::QuestRoute
{
public:
  FesHlw003() : QuestRoute( 66701 )
  {
    step( 0, Trigger::Talk, 1005480, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 1005478, { dialogue( 3 ) } ).wear( 6108, 4 ).give( Counter::BL, 5 );
    step( 2, Trigger::Talk, 2002762, { dialogue( 5, NONE ) } ).withoutProgress().wear( 6108, 4 );
    step( 2, Trigger::UseItem, 2002762, { dialogue( 7 ) } ).count( Counter::AL, 5, 1 ).spend( Counter::BL ).wear( 6108, 4 );
    step( 2, Trigger::Talk, 2002763, { dialogue( 8, NONE ) } ).withoutProgress().wear( 6108, 4 );
    step( 2, Trigger::UseItem, 2002763, { dialogue( 10 ) } ).count( Counter::AL, 5, 2 ).spend( Counter::BL ).wear( 6108, 4 );
    step( 2, Trigger::Talk, 2002764, { dialogue( 11, NONE ) } ).withoutProgress().wear( 6108, 4 );
    step( 2, Trigger::UseItem, 2002764, { dialogue( 13 ) } ).count( Counter::AL, 5, 3 ).spend( Counter::BL ).wear( 6108, 4 );
    step( 2, Trigger::Talk, 2002765, { dialogue( 14, NONE ) } ).withoutProgress().wear( 6108, 4 );
    step( 2, Trigger::UseItem, 2002765, { dialogue( 16 ) } ).count( Counter::AL, 5, 4 ).spend( Counter::BL ).wear( 6108, 4 );
    step( 2, Trigger::Talk, 2002766, { dialogue( 17, NONE ) } ).withoutProgress().wear( 6108, 4 );
    step( 2, Trigger::UseItem, 2002766, { dialogue( 19 ) } ).count( Counter::AL, 5, 5 ).spend( Counter::BL ).wear( 6108, 4 );
    step( SeqFinish, Trigger::Talk, 1005480, { rewards( 21 ) } ).wear( 6108, 22 );
  }
};

EXPOSE_SCRIPT( FesHlw003 );
