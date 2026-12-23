#include "quest/QuestRoute.h"

using namespace Sapphire;

// Dirt and Ashes
class GaiUsc501 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc501() : QuestRoute( 66525 )
  {
    step( 0, Trigger::Talk, 1006544, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CL, 1 );
    step( 1, Trigger::Talk, 2002208, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002208, { dialogue( 3 ) } ).count( Counter::AH, 3, 1 ).collect( Counter::CH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2002584, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002584, { dialogue( 5 ) } ).count( Counter::AH, 3, 2 ).collect( Counter::CH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2002605, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002605, { dialogue( 7 ) } ).count( Counter::AH, 3, 3 ).collect( Counter::CH ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1006544, { prompt( 8 ), rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc501 );
