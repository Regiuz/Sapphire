#include "quest/QuestRoute.h"

using namespace Sapphire;

// Too Many Cooks
class GaiUsc207 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc207() : QuestRoute( 66502 )
  {
    step( 0, Trigger::Talk, 1006506, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002188, { dialogue( 3 ) } ).interact( 1 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006506, { prompt( 4 ), rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc207 );
