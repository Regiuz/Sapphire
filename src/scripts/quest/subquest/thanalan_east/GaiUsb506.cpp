#include "quest/QuestRoute.h"

using namespace Sapphire;

// Scent of Cinnamon
class GaiUsb506 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb506() : QuestRoute( 66411 )
  {
    step( 0, Trigger::Talk, 1006360, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1003946, { dialogue( 2 ) } ).count( Counter::AL, 1, 1 ).collect( Counter::BL )
      .give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 1004575, { dialogue( 3 ) } ).count( Counter::BH, 1, 2 ).collect( Counter::CH )
      .give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1004506, { prompt( 4 ), dialogue( 5 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1006355, { prompt( 6 ), dialogue( 7 ) } );
    step( SeqFinish, Trigger::Talk, 1006360, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb506 );
