#include "quest/QuestRoute.h"

using namespace Sapphire;

// What Goes Around
class SubSea072 : public ScriptAPI::QuestRoute
{
public:
  SubSea072() : QuestRoute( 66020 )
  {
    step( 0, Trigger::Talk, 1002653, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1002654, { dialogue( 1 ) } ).count( Counter::AL, 3, 1 );
    step( 1, Trigger::Talk, 1002655, { dialogue( 2 ) } ).count( Counter::AL, 3, 2 );
    step( 1, Trigger::Talk, 1002656, { dialogue( 3 ) } ).count( Counter::AL, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1002652, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( SubSea072 );
