#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Gift of Joy (The Lavender Beds)
class FesXms001 : public ScriptAPI::QuestRoute
{
public:
  FesXms001() : QuestRoute( 65783 )
  {
    step( 0, Trigger::Talk, 1010744, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 131146, { dialogue( 3 ) } )
      .count( Counter::AH, 4, 1 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 131153, { dialogue( 6 ) } )
      .count( Counter::AH, 4, 2 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 131154, { dialogue( 9 ) } )
      .count( Counter::AH, 4, 3 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 2005003, { dialogue( 12 ) } )
      .interact( 53 )
      .count( Counter::AH, 4, 4 )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1010744, { dialogue( 14 ) } ).give( Counter::CH, 1 );
    step( 3, Trigger::Talk, 1010758, { prompt( 16 ), dialogue( 17 ) } ).count( Counter::AH, 3, 1 );
    step( 3, Trigger::Talk, 1010759, { prompt( 18 ), dialogue( 19 ) } ).count( Counter::AH, 3, 2 );
    step( 3, Trigger::Talk, 1010760, { prompt( 21 ), dialogue( 22 ) } ).count( Counter::AH, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1010744, { prompt( 24 ), rewards( 29 ) } );
  }
};

EXPOSE_SCRIPT( FesXms001 );
