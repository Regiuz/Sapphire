#include "quest/QuestRoute.h"

using namespace Sapphire;

// History Repeating
class GaiUsc208 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc208() : QuestRoute( 66503 )
  {
    step( 0, Trigger::Talk, 1006503, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006507, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1007716, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 2002189, { prompt( 9 ) } ).challenge( 86 );
    step( 3, Trigger::Talk, 1007716, { dialogue( 14 ) } ).withoutProgress();
    step( 4, Trigger::Talk, 1007716, { dialogue( 15 ) } );
    step( 5, Trigger::Talk, 1006503, { dialogue( 16 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006497, { prompt( 17 ), rewards( 18 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc208 );
