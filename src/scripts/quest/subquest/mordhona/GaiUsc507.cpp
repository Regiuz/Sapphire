#include "quest/QuestRoute.h"

using namespace Sapphire;

// Holier than Thou
class GaiUsc507 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc507() : QuestRoute( 66531 )
  {
    step( 0, Trigger::Talk, 1006549, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 727 ).when( 647 ).count( Counter::AL, 4 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Kill, 728 ).when( 646 ).count( Counter::AL, 4 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Kill, 729 ).when( 648 ).count( Counter::AL, 4 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 2, Trigger::Talk, 1006549, { prompt( 2 ), dialogue( 3 ) } ).give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 2002212, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 2002212, { dialogue( 5 ) } ).ambush( 1, { 4299869 } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006549, { prompt( 6 ), rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc507 );
