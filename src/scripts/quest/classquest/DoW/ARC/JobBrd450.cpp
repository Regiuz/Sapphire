#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Doing It the Bard Way
class JobBrd450 : public ScriptAPI::ArrJobQuest
{
public:
  JobBrd450() : ArrJobQuest( 66624 )
  {
    step( 0, Trigger::Talk, 1006750, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::UseItem, 2002367, { prompt( 3 ) } ).challenge( 77 );
    step( SeqFinish, Trigger::Talk, 1006750, { rewards( 4 ), dialogue( 5 ) } );
  }
};

EXPOSE_SCRIPT( JobBrd450 );
