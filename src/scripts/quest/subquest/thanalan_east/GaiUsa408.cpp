#include "quest/QuestRoute.h"

using namespace Sapphire;

// Buzz Off, Birds
class GaiUsa408 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa408() : QuestRoute( 66286 )
  {
    step( 0, Trigger::Talk, 1006208, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 12 ).when( 301 ).count( Counter::AL, 4 );
    step( SeqFinish, Trigger::Talk, 1006208, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa408 );
