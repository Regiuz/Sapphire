#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Parley in the Sagolii
class JobPld451 : public ScriptAPI::ArrJobQuest
{
public:
  JobPld451() : ArrJobQuest( 66595 )
  {
    step( 0, Trigger::Talk, 1006747, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002356, { prompt( 3 ) } ).interact( 12 ).challenge( 68 );
    step( SeqFinish, Trigger::Talk, 1006747, { rewards( 4 ), dialogue( 5 ) } );
  }
};

EXPOSE_SCRIPT( JobPld451 );
