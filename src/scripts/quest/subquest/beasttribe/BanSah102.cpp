#include "quest/QuestRoute.h"

using namespace Sapphire;

// Standard Procedure
class BanSah102 : public ScriptAPI::QuestRoute
{
public:
  BanSah102() : QuestRoute( 66916 )
  {
    step( 0, Trigger::Talk, 1005938, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BL, 2 );
    step( 1, Trigger::Talk, 2003871, { dialogue( 3, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003871 ).count( Counter::AH, 2, 1 ).spend( Counter::BL );
    step( 1, Trigger::Talk, 2003872, { dialogue( 5, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003872 ).count( Counter::AH, 2, 2 ).spend( Counter::BL );
    step( SeqFinish, Trigger::Talk, 1005938, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( BanSah102 );
