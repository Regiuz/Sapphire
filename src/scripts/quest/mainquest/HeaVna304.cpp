#include "quest/QuestRoute.h"

using namespace Sapphire;

// From One Heretic to Another
class HeaVna304 : public ScriptAPI::QuestRoute
{
public:
  HeaVna304() : QuestRoute( 67141 )
  {
    step( 0, Trigger::Talk, 1012592, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2005432 ).interact( 1 ).count( Counter::AL, 3, 1 );
    step( 1, Trigger::Talk, 2005433 ).interact( 1 ).count( Counter::AL, 3, 2 );
    step( 1, Trigger::Talk, 2005434 ).interact( 1 ).count( Counter::AL, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1012601, { prompt( 15 ), rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna304 );
