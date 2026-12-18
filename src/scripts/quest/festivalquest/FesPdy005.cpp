#include "quest/QuestRoute.h"

using namespace Sapphire;

// Say It with Peaches
class FesPdy005 : public ScriptAPI::QuestRoute
{
public:
  FesPdy005() : QuestRoute( 66842 )
  {
    step( 0, Trigger::Talk, 1004093, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } ).give( Counter::CH, 1 );
    step( 1, Trigger::UseItem, 1005904 ).count( Counter::AH, 3, 1 );
    step( 1, Trigger::UseItem, 1005905 ).count( Counter::AH, 3, 2 );
    step( 1, Trigger::UseItem, 1005906 ).count( Counter::AH, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1004093, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( FesPdy005 );
