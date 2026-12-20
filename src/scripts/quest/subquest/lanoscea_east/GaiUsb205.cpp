#include "quest/QuestRoute.h"

using namespace Sapphire;

// Buffaloed All the Way
class GaiUsb205 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb205() : QuestRoute( 66372 )
  {
    step( 0, Trigger::Talk, 1006271, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 322 ).when( 1313 ).count( Counter::AL, 6 );
    step( SeqFinish, Trigger::Talk, 1006271, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb205 );
