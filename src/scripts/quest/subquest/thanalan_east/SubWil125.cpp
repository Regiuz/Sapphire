#include "quest/QuestRoute.h"

using namespace Sapphire;

// Purging the Earth
class SubWil125 : public ScriptAPI::QuestRoute
{
public:
  SubWil125() : QuestRoute( 66171 )
  {
    step( 0, Trigger::Talk, 1003940, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 131 ).when( 113 ).count( Counter::AL, 3 );
    step( SeqFinish, Trigger::Talk, 1004531, { rewards( 1 ) } );
  }
};

EXPOSE_SCRIPT( SubWil125 );
