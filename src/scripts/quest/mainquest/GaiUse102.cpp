#include "quest/QuestRoute.h"

using namespace Sapphire;

// Moving On
class GaiUse102 : public ScriptAPI::QuestRoute
{
public:
  GaiUse102() : QuestRoute( 66712 )
  {
    step( 0, Trigger::Talk, 1006693, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007722, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006355, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1007740, { dialogue( 5 ) } );
    step( SeqFinish, Trigger::Talk, 1006355, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse102 );
