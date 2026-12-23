#include "quest/QuestRoute.h"

using namespace Sapphire;

// Wag the Sea Dogs
class GaiUsc808 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc808() : QuestRoute( 66568 )
  {
    step( 0, Trigger::Talk, 1006617, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006626, { dialogue( 2 ) } );
    step( 2, Trigger::Kill, 768 ).when( 565 ).count( Counter::AL, 2 );
    step( SeqFinish, Trigger::Talk, 1006617, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc808 );
