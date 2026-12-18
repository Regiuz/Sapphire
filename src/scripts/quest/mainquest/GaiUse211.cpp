#include "quest/QuestRoute.h"

using namespace Sapphire;

// Writhing in the Dark
class GaiUse211 : public ScriptAPI::QuestRoute
{
public:
  GaiUse211() : QuestRoute( 66891 )
  {
    step( 0, Trigger::Talk, 1008663, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::UseItem, 2003579 ).count( Counter::AL, 6, 1 ).ambush( 1, { 4622527, 4622528 } );
    step( 1, Trigger::UseItem, 2003580 ).count( Counter::AL, 6, 2 ).ambush( 3, { 4622530, 4622531 } );
    step( 1, Trigger::UseItem, 2003581 ).count( Counter::AL, 6, 3 ).ambush( 5, { 4622533, 4622534 } );
    step( 1, Trigger::UseItem, 2003582 ).count( Counter::AL, 6, 4 ).ambush( 7, { 4622536 } );
    step( 1, Trigger::UseItem, 2003583 ).count( Counter::AL, 6, 5 ).ambush( 8, { 4622537 } );
    step( 1, Trigger::UseItem, 2003584 ).count( Counter::AL, 6, 6 ).ambush( 17, { 4622538, 4622539 } );
    step( 2, Trigger::Talk, 1008705, { dialogue( 29 ) } );
    step( SeqFinish, Trigger::Talk, 1008565, { rewards( 44, HIDE_HOTBAR | CONDITION_CUTSCENE ) } );
  }
};

EXPOSE_SCRIPT( GaiUse211 );
