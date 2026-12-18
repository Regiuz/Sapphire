#include "quest/QuestRoute.h"

using namespace Sapphire;

// Storms on the Horizon
class SubWil086 : public ScriptAPI::QuestRoute
{
public:
  SubWil086() : QuestRoute( 65870 )
  {
    step( 0, Trigger::Talk, 1002067, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1002068, { rewards( 1 ) } );
  }
};

EXPOSE_SCRIPT( SubWil086 );
