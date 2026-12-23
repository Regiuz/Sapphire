#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Strangers in a Strange Land
class JobNin501 : public ScriptAPI::ArrJobQuest
{
public:
  JobNin501() : ArrJobQuest( 65771 )
  {
    step( 0, Trigger::Talk, 1010139, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009943, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1013884, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 2005921, { dialogue( 9 ) } ).interact( 41 );
    step( 4, Trigger::Talk, 2005922, { dialogue( 13 ) } ).interact( 41 );
    step( 5, Trigger::Talk, 2005923, { dialogue( 21 ) } ).interact( 41 );
    step( 6, Trigger::Talk, 1013892, { dialogue( 23 ) } );
    step( SeqFinish, Trigger::Talk, 1010139, { rewards( 25 ) } );
  }
};

EXPOSE_SCRIPT( JobNin501 );
