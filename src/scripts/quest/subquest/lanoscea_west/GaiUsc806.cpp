#include "quest/QuestRoute.h"

using namespace Sapphire;

// Culling the Horde
class GaiUsc806 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc806() : QuestRoute( 66566 )
  {
    step( 0, Trigger::Talk, 1006617, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 765 ).when( 386 ).count( Counter::AL, 4 );
    step( 1, Trigger::Kill, 766 ).when( 384 ).count( Counter::AL, 4 );
    step( 1, Trigger::Kill, 767 ).when( 389 ).count( Counter::AL, 4 );
    step( SeqFinish, Trigger::Talk, 1006617, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc806 );
