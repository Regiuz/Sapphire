#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Requiem for the Fallen
class JobBrd500 : public ScriptAPI::ArrJobQuest
{
public:
  JobBrd500() : ArrJobQuest( 66626 )
  {
    step( 0, Trigger::Talk, 1006750, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::UseItem, 2002373, { prompt( 3 ) } ).challenge( 78 );
    step( SeqFinish, Trigger::Talk, 1007891, { rewards( 4 ), dialogue( 5 ) } );
  }
};

EXPOSE_SCRIPT( JobBrd500 );
