#include "quest/classquest/ArrJobQuest.h"

using namespace Sapphire;

// Pirates versus Ninjas
class JobNin400 : public ScriptAPI::ArrJobQuest
{
public:
  JobNin400() : ArrJobQuest( 65752 )
  {
    step( 0, Trigger::Talk, 1010139, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1010619, { rewards( 3 ), dialogue( 4 ) } );
  }
};

EXPOSE_SCRIPT( JobNin400 );
