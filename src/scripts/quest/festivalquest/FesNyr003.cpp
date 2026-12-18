#include "quest/QuestRoute.h"

using namespace Sapphire;

// Heavens Know You're Fast
class FesNyr003 : public ScriptAPI::QuestRoute
{
public:
  FesNyr003() : QuestRoute( 66830 )
  {
    step( 0, Trigger::Talk, 1005660, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Range, 4509133, { dialogue( 3 ) } );
    step( 2, Trigger::Range, 4509149, { dialogue( 10 ) } );
    step( 3, Trigger::Range, 4509635, { dialogue( 20, NONE ) } );
    step( 4, Trigger::Range, 4509640, { dialogue( 30, NONE ) } );
    step( 5, Trigger::Range, 4509644, { dialogue( 40, NONE ) } ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 1005661, { dialogue( 50, NONE ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1005660, { prompt( 71 ), rewards( 72 ) } );
  }
};

EXPOSE_SCRIPT( FesNyr003 );
