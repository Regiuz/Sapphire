#include "quest/QuestRoute.h"

using namespace Sapphire;

// Passing the Blade
class SubWil084 : public ScriptAPI::QuestRoute
{
public:
  SubWil084() : QuestRoute( 65868 )
  {
    step( 0, Trigger::Talk, 1001605, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1002058, { prompt( 1 ), rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubWil084 );
