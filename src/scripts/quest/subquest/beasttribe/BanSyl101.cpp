#include "quest/QuestRoute.h"

using namespace Sapphire;

// Deck the Hut
class BanSyl101 : public ScriptAPI::QuestRoute
{
public:
  BanSyl101() : QuestRoute( 66793 )
  {
    step( 0, Trigger::Talk, 1005561, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2003155, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003155 ).count( Counter::AL, 8, 1 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2003156, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003156 ).count( Counter::AL, 8, 2 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2003157, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003157 ).count( Counter::AL, 8, 3 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2003158, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003158 ).count( Counter::AL, 8, 4 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2003159, { dialogue( 10, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003159 ).count( Counter::AL, 8, 5 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2003160, { dialogue( 12, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003160 ).count( Counter::AL, 8, 6 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2003161, { dialogue( 14, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003161 ).count( Counter::AL, 8, 7 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2003162, { dialogue( 16, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003162 ).count( Counter::AL, 8, 8 ).spend( Counter::BH );
    step( 2, Trigger::Talk, 1000540, { dialogue( 18 ) } );
    step( SeqFinish, Trigger::Talk, 1005561, { rewards( 37 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl101 );
