#include "quest/QuestRoute.h"

using namespace Sapphire;

// Leves of Quarrymill
class SubFst100 : public ScriptAPI::QuestRoute
{
public:
  SubFst100() : QuestRoute( 65979 )
  {
    step( 0, Trigger::Talk, 1000823, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1000823, { dialogue( 3 ) } ).waitForTrial();
    step( SeqFinish, Trigger::Talk, 1000823, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubFst100 );
