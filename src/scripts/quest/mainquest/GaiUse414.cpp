#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Simple Plan
class GaiUse414 : public ScriptAPI::QuestRoute
{
public:
  GaiUse414() : QuestRoute( 65618 )
  {
    step( 0, Trigger::Talk, 1010147, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2004661, { dialogue( 3, HIDE_HOTBAR | CONDITION_CUTSCENE ) } ).interact( 12 );
    step( 2, Trigger::Talk, 1010039, { dialogue( 9 ) } );
    step( SeqFinish, Trigger::Talk, 1010147, { dialogue( 15, HIDE_HOTBAR | CONDITION_CUTSCENE ), rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse414 );
