#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Peach by Any Other Name
class FesPdy004 : public ScriptAPI::QuestRoute
{
public:
  FesPdy004() : QuestRoute( 66841 )
  {
    step( 0, Trigger::Talk, 1004093, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } ).give( Counter::CH, 1 );
    step( 1, Trigger::Talk, 1005901, { prompt( 3 ), dialogue( 4 ) } ).count( Counter::AH, 3, 1 );
    step( 1, Trigger::Talk, 1005902, { prompt( 6 ), dialogue( 7 ) } ).count( Counter::AH, 3, 2 );
    step( 1, Trigger::Talk, 1005903, { prompt( 9 ), dialogue( 10 ) } ).count( Counter::AH, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1004093, { rewards( 15 ) } );
  }
};

EXPOSE_SCRIPT( FesPdy004 );
