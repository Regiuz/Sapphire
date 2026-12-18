#include "quest/QuestRoute.h"

using namespace Sapphire;

// For Whom the Starlight Bell Tolls
class FesXms101 : public ScriptAPI::QuestRoute
{
public:
  FesXms101() : QuestRoute( 67760 )
  {
    step( 0, Trigger::Talk, 1016287, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1016271, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1016272, { dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1016272, { prompt( 6 ), dialogue( 7 ) } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 )
      .deliver( { { 13726, 1 } } );
    step( 4, Trigger::Talk, 1016273, { prompt( 9 ), dialogue( 10 ) } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1016371, { prompt( 12 ), dialogue( 13 ) } );
    step( 6, Trigger::Talk, 1016367, { dialogue( 17 ) } );
    step( 7, Trigger::Talk, 2006750, { dialogue( 26 ) } ).interact( 12 );
    step( SeqFinish, Trigger::Talk, 1016373, { rewards( 44 ) } );
  }
};

EXPOSE_SCRIPT( FesXms101 );
