#include "quest/QuestRoute.h"

using namespace Sapphire;

// Like Cats and Dogs
class SubSea156 : public ScriptAPI::QuestRoute
{
public:
  SubSea156() : QuestRoute( 66825 )
  {
    step( 0, Trigger::Talk, 1005394, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005392, { dialogue( 2 ) } );
    step( 2, Trigger::Range, 4497406, { dialogue( 4 ) } ).count( Counter::BH, 1 ).ambush( 1, { 4507187 } );
    step( 3, Trigger::Talk, 1005393, { dialogue( 8 ) } );
    step( SeqFinish, Trigger::Talk, 1005394, { rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( SubSea156 );
