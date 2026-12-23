#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Five Easy Pieces
class JobMnk500 : public ScriptAPI::ArrJobQuest
{
public:
  JobMnk500() : ArrJobQuest( 66602 )
  {
    step( 0, Trigger::Talk, 1006749, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Range, 4308828, { prompt( 2 ) } ).challenge( 71 );
    step( SeqFinish, Trigger::Talk, 1007899, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( JobMnk500 );
