#include "quest/QuestRoute.h"

using namespace Sapphire;

// Operation Crucible Down
class GaiUsc707 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc707() : QuestRoute( 66555 )
  {
    step( 0, Trigger::Talk, 1006325, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CH, 3 );
    step( 1, Trigger::Talk, 2002242, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002242, { dialogue( 3 ) } ).count( Counter::AH, 3, 1 ).spend( Counter::CH );
    step( 1, Trigger::Talk, 2002243, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002243, { dialogue( 5 ) } ).count( Counter::AH, 3, 2 ).spend( Counter::CH );
    step( 1, Trigger::Talk, 2002244, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002244, { dialogue( 7 ) } ).count( Counter::AH, 3, 3 ).spend( Counter::CH );
    step( SeqFinish, Trigger::Talk, 1006325, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc707 );
