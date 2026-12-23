#include "quest/QuestRoute.h"

using namespace Sapphire;

// Dead Is Dead
class GaiUsb704 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb704() : QuestRoute( 66435 )
  {
    step( 0, Trigger::Talk, 1006400, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 731 ).when( 659 ).count( Counter::AL, 4 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( SeqFinish, Trigger::Talk, 1006400, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb704 );
