#include "quest/QuestRoute.h"

using namespace Sapphire;

// Tresses in Distress
class GaiUsc106 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc106() : QuestRoute( 66493 )
  {
    step( 0, Trigger::Talk, 1006209, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 204 ).when( 271 ).count( Counter::AL, 5 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 2, Trigger::Talk, 1006209, { prompt( 2 ), dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006209, { dialogue( 4, NONE ) } ).withoutProgress();
    step( SeqFinish, Trigger::UseItem, 1006209, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc106 );
