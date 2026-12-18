#include "quest/QuestRoute.h"

using namespace Sapphire;

// Man's Best Fiend
class SubSea157 : public ScriptAPI::QuestRoute
{
public:
  SubSea157() : QuestRoute( 66826 )
  {
    step( 0, Trigger::Talk, 1005394, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1005392, { dialogue( 2 ) } ).give( Counter::BL, 1 );
    step( 2, Trigger::UseItem, 1005395, { dialogue( 4 ) } ).count( Counter::BH, 1 ).give( Counter::BH, 1 );
    step( 3, Trigger::Emote, 1005395, { dialogue( 8 ) } ).when( 35 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1005394, { prompt( 11 ), dialogue( 12 ), rewards( 13 ) } );
  }
};

EXPOSE_SCRIPT( SubSea157 );
