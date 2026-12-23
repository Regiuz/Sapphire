#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Gift of the Archmagus
class GaiUsd702 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd702() : QuestRoute( 66034 )
  {
    step( 0, Trigger::Talk, 1011655, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011655, { dialogue( 2 ) } ).withoutProgress();
    awaitDuty( 1 );
    step( SeqFinish, Trigger::Talk, 1011655, { prompt( 3 ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsd702 );
