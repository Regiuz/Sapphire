#include "quest/QuestRoute.h"

using namespace Sapphire;

// Primal Focus
class GaiUsd016 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd016() : QuestRoute( 66845 )
  {
    step( 0, Trigger::Talk, 1006951, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006951, { dialogue( 2 ) } ).withoutProgress();
    awaitDuty( 1 );
    step( SeqFinish, Trigger::Talk, 1006951, { prompt( 3 ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsd016 );
