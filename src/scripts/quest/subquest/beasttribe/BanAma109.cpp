#include "quest/QuestRoute.h"

using namespace Sapphire;

// Arms of the U
class BanAma109 : public ScriptAPI::QuestRoute
{
public:
  BanAma109() : QuestRoute( 66766 )
  {
    step( 0, Trigger::Talk, 1005550, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003136 ).count( Counter::AL, 3, 1 ).interact( 1 ).collect( Counter::CH ).give( Counter::BH, 3 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 1, Trigger::Talk, 2003140 ).count( Counter::AL, 3, 2 ).interact( 1 ).collect( Counter::CH ).give( Counter::BH, 3 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 1, Trigger::Talk, 2003141 ).count( Counter::AL, 3, 3 ).interact( 1 ).collect( Counter::CH ).give( Counter::BH, 3 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 1, Trigger::Talk, 2003147 ).count( Counter::AL, 3, 4 ).interact( 1 ).collect( Counter::CH ).give( Counter::BH, 3 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 1, Trigger::Talk, 2003148 ).count( Counter::AL, 3, 5 ).interact( 1 ).collect( Counter::CH ).give( Counter::BH, 3 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 1, Trigger::Kill, 740 ).when( 1388 ).count( Counter::CL, 1 ).give( Counter::BH, 3 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 1, Trigger::Kill, 741 ).when( 1389 ).count( Counter::DH, 1 ).give( Counter::BH, 3 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( SeqFinish, Trigger::Talk, 1005550, { prompt( 13 ), rewards( 14 ) } );
  }
};

EXPOSE_SCRIPT( BanAma109 );
