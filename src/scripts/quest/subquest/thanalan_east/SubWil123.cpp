#include "quest/QuestRoute.h"

using namespace Sapphire;

// Impish Implications
class SubWil123 : public ScriptAPI::QuestRoute
{
public:
  SubWil123() : QuestRoute( 66169 )
  {
    step( 0, Trigger::Talk, 1003940, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 21 ).when( 1198 ).count( Counter::AL, 4 );
    step( SeqFinish, Trigger::Talk, 1003940, { rewards( 1 ) } );
  }
};

EXPOSE_SCRIPT( SubWil123 );
