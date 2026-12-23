#include "quest/QuestRoute.h"

using namespace Sapphire;

// Feed Me
class BanSyl104 : public ScriptAPI::QuestRoute
{
public:
  BanSyl104() : QuestRoute( 66796 )
  {
    step( 0, Trigger::Talk, 1005561, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003221 ).count( Counter::AL, 3, 1 ).interact( 32 ).collect( Counter::BH ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003222 ).count( Counter::AL, 3, 2 ).interact( 32 ).collect( Counter::BH ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003223 ).count( Counter::AL, 3, 3 ).interact( 32 ).collect( Counter::BH ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003224 ).count( Counter::AL, 3, 4 ).interact( 32 ).collect( Counter::BH ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003225 ).count( Counter::AL, 3, 5 ).interact( 32 ).collect( Counter::BH ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003226 ).count( Counter::AL, 3, 6 ).interact( 32 ).collect( Counter::BH ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003227 ).count( Counter::AL, 3, 7 ).interact( 32 ).collect( Counter::BH ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003228 ).count( Counter::AL, 3, 8 ).interact( 32 ).collect( Counter::BH ).give( Counter::EH, 3 );
    step( 2, Trigger::Talk, 2003229, { dialogue( 20, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003229 ).count( Counter::AH, 3, 1 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003230, { dialogue( 23, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003230 ).count( Counter::AH, 3, 2 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003231, { dialogue( 26, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003231 ).count( Counter::AH, 3, 3 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003232, { dialogue( 29, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003232 ).count( Counter::AH, 3, 4 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003233, { dialogue( 32, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003233 ).count( Counter::AH, 3, 5 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003234, { dialogue( 35, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003234 ).count( Counter::AH, 3, 6 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003235, { dialogue( 38, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003235 ).count( Counter::AH, 3, 7 ).spend( Counter::EH );
    step( SeqFinish, Trigger::Talk, 1005561, { rewards( 41 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl104 );
