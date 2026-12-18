#include "quest/QuestRoute.h"

using namespace Sapphire;

// Through the Maelstrom
class GaiUse219 : public ScriptAPI::QuestRoute
{
public:
  GaiUse219() : QuestRoute( 66899 )
  {
    step( 0, Trigger::Talk, 1008696, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1008579, { dialogue( 4, HIDE_HOTBAR | CONDITION_CUTSCENE ), rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse219 );
