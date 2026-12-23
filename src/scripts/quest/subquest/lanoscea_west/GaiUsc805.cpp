#include "quest/QuestRoute.h"

using namespace Sapphire;

// Serpent's Tongue-lashing
class GaiUsc805 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc805() : QuestRoute( 66565 )
  {
    step( 0, Trigger::Talk, 1006615, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 773 ).when( 347 ).count( Counter::AL, 5 );
    step( 1, Trigger::Kill, 774 ).when( 345 ).count( Counter::AL, 5 );
    step( 1, Trigger::Kill, 776 ).when( 559 ).count( Counter::AL, 5 );
    step( SeqFinish, Trigger::Talk, 1006615, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc805 );
