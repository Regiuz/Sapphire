#include "quest/QuestRoute.h"

using namespace Sapphire;

// Bleeder of the Pack
class ClsExc250 : public ScriptAPI::QuestRoute
{
public:
  ClsExc250() : QuestRoute( 65854 )
  {
    step( 0, Trigger::Talk, 1000927, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1002682, { dialogue( 1 ) } );
    step( 2, Trigger::Talk, 1002685, { prompt( 2 ) } ).challenge( 27 );
    step( SeqFinish, Trigger::Talk, 1000927, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( ClsExc250 );
