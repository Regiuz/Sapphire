#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Journey of Purification
class JobWhm520 : public ScriptAPI::QuestRoute
{
public:
  JobWhm520() : QuestRoute( 67256 )
  {
    step( 0, Trigger::Talk, 1013609, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013610, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1013663, { prompt( 3 ) } ).challenge( 115 );
    step( 3, Trigger::Talk, 2005889, { dialogue( 15 ) } ).interact( 1 );
    step( SeqFinish, Trigger::Talk, 1013610, { rewards( 20 ) } );
  }
};

EXPOSE_SCRIPT( JobWhm520 );
