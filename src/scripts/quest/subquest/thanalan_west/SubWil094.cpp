#include "quest/QuestRoute.h"

using namespace Sapphire;

// This Fishwife's Life
class SubWil094 : public ScriptAPI::QuestRoute
{
public:
  SubWil094() : QuestRoute( 66042 )
  {
    step( 0, Trigger::Talk, 1002070, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 2001385 ).interact( 31 ).count( Counter::AL, 3, 1 );
    step( 1, Trigger::Talk, 2001386 ).interact( 31 ).count( Counter::AL, 3, 2 );
    step( 1, Trigger::Talk, 2001387 ).interact( 31 ).count( Counter::AL, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1002070, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( SubWil094 );
