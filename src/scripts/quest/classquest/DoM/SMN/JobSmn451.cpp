#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Austerities of Wind
class JobSmn451 : public ScriptAPI::ArrJobQuest
{
public:
  JobSmn451() : ArrJobQuest( 66631 )
  {
    step( 0, Trigger::Talk, 1006756, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006792, { prompt( 2 ) } ).challenge( 81 );
    step( 2, Trigger::Talk, 1006792, { dialogue( 5 ) } );
    step( SeqFinish, Trigger::Talk, 1006756, { rewards( 6 ), dialogue( 7 ) } );
  }
};

EXPOSE_SCRIPT( JobSmn451 );
