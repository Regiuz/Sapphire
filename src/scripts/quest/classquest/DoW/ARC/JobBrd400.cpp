#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Bard's-eye View
class JobBrd400 : public ScriptAPI::ArrJobQuest
{
public:
  JobBrd400() : ArrJobQuest( 66623 )
  {
    step( 0, Trigger::Talk, 1006750, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002365, { dialogue( 2 ) } ).interact( 12 ).ambush( 1, { 4305478, 4305479 } );
    step( SeqFinish, Trigger::Talk, 1006750, { rewards( 4 ), dialogue( 5 ) } );
  }
};

EXPOSE_SCRIPT( JobBrd400 );
