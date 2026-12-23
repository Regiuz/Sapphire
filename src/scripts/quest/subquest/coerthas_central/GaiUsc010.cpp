#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Heart Divided
class GaiUsc010 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc010() : QuestRoute( 66483 )
  {
    step( 0, Trigger::Talk, 1006480, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 644 ).when( 790 ).count( Counter::AL, 3 );
    step( SeqFinish, Trigger::Talk, 1006480, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc010 );
