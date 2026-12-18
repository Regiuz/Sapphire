#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Pair of Hearts
class FesVlt203 : public ScriptAPI::QuestRoute
{
public:
  FesVlt203() : QuestRoute( 67756 )
  {
    step( 0, Trigger::Talk, 1016434, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1016436, { dialogue( 2 ) } ).count( Counter::AH, 2, 1 ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1016444, { dialogue( 3 ) } ).count( Counter::AH, 2, 2 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1016437, { dialogue( 5 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1016434, { dialogue( 7 ) } );
    step( 4, Trigger::Talk, 1016446, { prompt( 11 ), dialogue( 12 ) } );
    step( SeqFinish, Trigger::Talk, 1016448, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( FesVlt203 );
