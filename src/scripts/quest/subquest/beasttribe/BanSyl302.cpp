#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Sticky Situation
class BanSyl302 : public ScriptAPI::QuestRoute
{
public:
  BanSyl302() : QuestRoute( 66814 )
  {
    step( 0, Trigger::Talk, 1005563, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 763 ).when( 2317 ).count( Counter::BH, 3 ).give( Counter::EH, 3 );
    step( 1, Trigger::Kill, 764 ).when( 2318 ).count( Counter::BH, 3 ).give( Counter::EH, 3 );
    step( 1, Trigger::Kill, 762 ).when( 2319 ).count( Counter::BH, 3 ).give( Counter::EH, 3 );
    step( 2, Trigger::Talk, 2003097, { dialogue( 3, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003097 ).count( Counter::AH, 3, 1 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003098, { dialogue( 5, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003098 ).count( Counter::AH, 3, 2 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003099, { dialogue( 7, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003099 ).count( Counter::AH, 3, 3 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003100, { dialogue( 9, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003100 ).count( Counter::AH, 3, 4 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003101, { dialogue( 11, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003101 ).count( Counter::AH, 3, 5 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003102, { dialogue( 13, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003102 ).count( Counter::AH, 3, 6 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003104, { dialogue( 15, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003104 ).count( Counter::AH, 3, 7 ).spend( Counter::EH );
    step( SeqFinish, Trigger::Talk, 1005563, { rewards( 25 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl302 );
