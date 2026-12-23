#include "quest/QuestRoute.h"

using namespace Sapphire;

// Misery Loves Company
class BanKob107 : public ScriptAPI::QuestRoute
{
public:
  BanKob107() : QuestRoute( 66867 )
  {
    step( 0, Trigger::Talk, 1005928, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 3 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 1005932, { dialogue( 2 ) } ).give( Counter::CH, 3 ).give( Counter::CL, 1 );
    step( 2, Trigger::Talk, 2003805, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003805 ).count( Counter::AH, 3, 1 ).give( Counter::BH, 1 ).spend( Counter::CH );
    step( 2, Trigger::Talk, 2003806, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003806 ).count( Counter::AH, 3, 2 ).give( Counter::BH, 1 ).spend( Counter::CH );
    step( 2, Trigger::Talk, 2003807, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003807 ).count( Counter::AH, 3, 3 ).give( Counter::BH, 1 ).spend( Counter::CH );
    step( 3, Trigger::Talk, 2003808, { dialogue( 14, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 2003808 ).count( Counter::AL, 1, 1 ).spend( Counter::BH );
    step( SeqFinish, Trigger::Talk, 1005928, { rewards( 26 ) } );
  }
};

EXPOSE_SCRIPT( BanKob107 );
