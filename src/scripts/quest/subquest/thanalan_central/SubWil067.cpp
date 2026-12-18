#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Slaying of the Shrews
class SubWil067 : public ScriptAPI::QuestRoute
{
public:
  SubWil067() : QuestRoute( 65857 )
  {
    step( 0, Trigger::Talk, 1001457, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 2000372 ).interact( 1 ).count( Counter::AH, 3, 1 ).ambush( 1, { 3785533 } );
    step( 1, Trigger::Talk, 2000373 ).interact( 1 ).count( Counter::AH, 3, 2 ).ambush( 2, { 3785534 } );
    step( 1, Trigger::Talk, 2000374 ).interact( 1 ).count( Counter::AH, 3, 3 ).ambush( 3, { 3785535 } );
    step( SeqFinish, Trigger::Talk, 1001457, { rewards( 19 ) } );
  }
};

EXPOSE_SCRIPT( SubWil067 );
