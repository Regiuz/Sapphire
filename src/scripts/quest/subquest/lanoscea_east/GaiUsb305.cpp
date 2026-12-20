#include "quest/QuestRoute.h"

using namespace Sapphire;

// That Weight
class GaiUsb305 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb305() : QuestRoute( 66382 )
  {
    step( 0, Trigger::Talk, 1006312, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 136 ).when( 396 ).count( Counter::AL, 5 );
    step( SeqFinish, Trigger::Talk, 1006312, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb305 );
