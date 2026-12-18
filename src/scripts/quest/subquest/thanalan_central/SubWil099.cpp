#include "quest/QuestRoute.h"

using namespace Sapphire;

// Need Not Apply in Person
class SubWil099 : public ScriptAPI::QuestRoute
{
public:
  SubWil099() : QuestRoute( 66067 )
  {
    step( 0, Trigger::Talk, 1001603, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1001436, { prompt( 1 ), rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubWil099 );
