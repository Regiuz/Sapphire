#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Austerities of Earth
class JobSmn350 : public ScriptAPI::ArrJobQuest
{
public:
  JobSmn350() : ArrJobQuest( 66628 )
  {
    step( 0, Trigger::Talk, 1006756, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006787, { prompt( 2 ) } ).challenge( 80 );
    step( 2, Trigger::Talk, 1006787, { dialogue( 5 ) } );
    step( SeqFinish, Trigger::Talk, 1006756, { rewards( 6 ), dialogue( 7 ) } );
  }
};

EXPOSE_SCRIPT( JobSmn350 );
