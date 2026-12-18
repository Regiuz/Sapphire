#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Cannon-do Spirit
class FesSum008 : public ScriptAPI::QuestRoute
{
public:
  FesSum008() : QuestRoute( 67077 )
  {
    step( 0, Trigger::Talk, 1009249, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Hit, 3238 ).when( 2630 ).count( Counter::CH, 2 );
    step( 1, Trigger::Hit, 3111 ).when( 2630 ).count( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1009249, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( FesSum008 );
