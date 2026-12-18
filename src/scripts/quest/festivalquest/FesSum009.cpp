#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Very Cherry Bomb
class FesSum009 : public ScriptAPI::QuestRoute
{
public:
  FesSum009() : QuestRoute( 67078 )
  {
    step( 0, Trigger::Talk, 1009250, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 3109 );
    step( SeqFinish, Trigger::Talk, 1009250, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( FesSum009 );
