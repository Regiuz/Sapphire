#include "quest/QuestRoute.h"

using namespace Sapphire;

// Oh Captain, My Captain
class SubWil088 : public ScriptAPI::QuestRoute
{
public:
  SubWil088() : QuestRoute( 65872 )
  {
    step( 0, Trigger::Talk, 1002071, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1003816, { prompt( 2 ) } ).challenge( 39 );
    step( SeqFinish, Trigger::Talk, 1002058, { rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( SubWil088 );
