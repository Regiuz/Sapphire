#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Threat of Superiority
class ClsThm150 : public ScriptAPI::QuestRoute
{
public:
  ClsThm150() : QuestRoute( 65886 )
  {
    step( 0, Trigger::Talk, 1001708, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001711, { dialogue( 1 ) } );
    step( 2, Trigger::Emote, 1002300, { dialogue( 3 ) } ).when( 10 ).count( Counter::AL, 3, 1 );
    step( 2, Trigger::Emote, 1002301, { dialogue( 6 ) } ).when( 10 ).count( Counter::AL, 3, 2 );
    step( 2, Trigger::Emote, 1002302, { dialogue( 9 ) } ).when( 10 ).count( Counter::AL, 3, 3 );
    step( 3, Trigger::Talk, 1001711, { dialogue( 11 ) } );
    step( 4, Trigger::Talk, 2001470, { prompt( 13 ) } ).interact( 11 ).challenge( 40 );
    step( SeqFinish, Trigger::Talk, 1001711, { rewards( 14 ) } );
  }
};

EXPOSE_SCRIPT( ClsThm150 );
