#include "quest/QuestRoute.h"

using namespace Sapphire;

// Leves of Camp Tranquil
class SubFst101 : public ScriptAPI::QuestRoute
{
public:
  SubFst101() : QuestRoute( 65980 )
  {
    step( 0, Trigger::Talk, 1002397, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1002397, { dialogue( 3 ) } ).waitForTrial();
    step( SeqFinish, Trigger::Talk, 1002397, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubFst101 );
