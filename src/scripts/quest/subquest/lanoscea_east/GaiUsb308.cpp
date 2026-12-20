#include "quest/QuestRoute.h"

using namespace Sapphire;

// Anise, Chocolate, and a Hint of Toad
class GaiUsb308 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb308() : QuestRoute( 66385 )
  {
    step( 0, Trigger::Talk, 1006307, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 26 ).when( 26 ).count( Counter::AL, 3 );
    step( SeqFinish, Trigger::Talk, 1006307, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb308 );
