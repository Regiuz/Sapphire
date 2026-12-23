#include "quest/QuestRoute.h"

using namespace Sapphire;

// Salving the Wounds
class GaiUsb909 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb909() : QuestRoute( 66468 )
  {
    step( 0, Trigger::Talk, 1006456, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 143 ).when( 2156 ).count( Counter::AL, 4 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( SeqFinish, Trigger::Talk, 1006456, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb909 );
