#include "quest/QuestRoute.h"

using namespace Sapphire;

// Last Letter to Lost Hope
class SubWil082 : public ScriptAPI::QuestRoute
{
public:
  SubWil082() : QuestRoute( 65866 )
  {
    step( 0, Trigger::Talk, 1002058, { prompt( 0 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1001604, { dialogue( 1 ), dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1001605, { prompt( 3 ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( SubWil082 );
