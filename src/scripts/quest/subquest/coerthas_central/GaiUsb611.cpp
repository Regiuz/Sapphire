#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sheep to the Slaughter
class GaiUsb611 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb611() : QuestRoute( 66429 )
  {
    step( 0, Trigger::Talk, 1006387, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 719 ).when( 795 ).count( Counter::AL, 6 ).collect( Counter::BH, 2 ).collect( Counter::BL, 2 ).give( Counter::CL, 12 ).give( Counter::DH, 12 );
    step( 2, Trigger::Talk, 1006388, { prompt( 2 ), dialogue( 3 ) } ).count( Counter::AH, 4, 1 ).spend( Counter::CL, 3 ).spend( Counter::DH, 3 );
    step( 2, Trigger::Talk, 1006389, { prompt( 4 ), dialogue( 5 ) } ).count( Counter::AH, 4, 2 ).spend( Counter::CL, 3 ).spend( Counter::DH, 3 );
    step( 2, Trigger::Talk, 1006390, { prompt( 6 ), dialogue( 7 ) } ).count( Counter::AH, 4, 3 ).spend( Counter::CL, 3 ).spend( Counter::DH, 3 );
    step( 2, Trigger::Talk, 1006391, { prompt( 8 ), dialogue( 9 ) } ).count( Counter::AH, 4, 4 ).spend( Counter::CL, 3 ).spend( Counter::DH, 3 );
    step( SeqFinish, Trigger::Talk, 1006387, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb611 );
