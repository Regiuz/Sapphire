#include "quest/QuestRoute.h"

using namespace Sapphire;

// Shocking Developments
class BanSyl206 : public ScriptAPI::QuestRoute
{
public:
  BanSyl206() : QuestRoute( 66808 )
  {
    step( 0, Trigger::Talk, 1005562, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 3 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 2003142, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003142 ).count( Counter::AL, 3, 1 ).give( Counter::BH, 1 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2003143, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003143 ).count( Counter::AL, 3, 2 ).give( Counter::BH, 1 ).spend( Counter::BH );
    step( 1, Trigger::Talk, 2003144, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003144 ).count( Counter::AL, 3, 3 ).give( Counter::BH, 1 ).spend( Counter::BH );
    step( 2, Trigger::Talk, 2003145, { dialogue( 11, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003145 ).count( Counter::AL, 1, 1 ).spend( Counter::BH );
    step( SeqFinish, Trigger::Talk, 1005562, { rewards( 14 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl206 );
