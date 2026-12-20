#include "quest/QuestRoute.h"

using namespace Sapphire;

// Microbrewing
class GaiUsa302 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa302() : QuestRoute( 66270 )
  {
    step( 0, Trigger::Talk, 1006193, { prompt( 0 ) } ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 2001945, { dialogue( 1 ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2001945, { dialogue( 2 ) } )
      .count( Counter::BH, 1, 1 ).spend( Counter::BL ).collect( Counter::CH )
      .give( Counter::BL, 1 ).give( Counter::CH, 5 );
    step( 1, Trigger::Kill, 28 ).when( 28 ).count( Counter::AL, 5 ).collect( Counter::CL )
      .give( Counter::BL, 1 ).give( Counter::CH, 5 );
    step( SeqFinish, Trigger::Talk, 1006193, { prompt( 3 ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa302 );
