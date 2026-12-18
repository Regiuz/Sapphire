#include "quest/QuestRoute.h"

using namespace Sapphire;

// Wake of Destruction
class ClsExc101 : public ScriptAPI::QuestRoute
{
public:
  ClsExc101() : QuestRoute( 65851 )
  {
    step( 0, Trigger::Talk, 1000927, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 5 ).when( 408 ).count( Counter::AL, 3 );
    step( 2, Trigger::Talk, 1000927, { dialogue( 2 ) } );
    step( 3, Trigger::Talk, 2000287, { dialogue( 4 ) } )
      .interact( 16 )
      .ambush( 1, { 3633026, 4087073, 4087074, 4087075 } );
    step( SeqFinish, Trigger::Talk, 1000927, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( ClsExc101 );
