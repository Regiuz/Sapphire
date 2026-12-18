#include "quest/QuestRoute.h"

using namespace Sapphire;

// Heir Today, Gone Tomorrow
class SubWil083 : public ScriptAPI::QuestRoute
{
public:
  SubWil083() : QuestRoute( 65867 )
  {
    step( 0, Trigger::Talk, 1001605, { prompt( 0 ) } );
    step( 1, Trigger::Range, 4143296, { dialogue( 1 ) } ).count( Counter::BL, 1, 1 ).ambush( 1, { 4142933 } );
    step( 1, Trigger::Kill, 352 ).count( Counter::AL, 2 );
    step( 1, Trigger::Kill, 353 ).count( Counter::BH, 2 );
    step( SeqFinish, Trigger::Talk, 1001605, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( SubWil083 );
