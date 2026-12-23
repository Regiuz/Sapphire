#include "quest/QuestRoute.h"

using namespace Sapphire;

// No Such Thing as a Free Lunch
class BanKob102 : public ScriptAPI::QuestRoute
{
public:
  BanKob102() : QuestRoute( 66862 )
  {
    step( 0, Trigger::Talk, 1005928, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003774 ).count( Counter::AL, 3, 1 ).interact( 2 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2003775 ).count( Counter::AL, 3, 2 ).interact( 2 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004020 ).count( Counter::AL, 3, 3 ).interact( 2 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004021 ).count( Counter::AL, 3, 4 ).interact( 2 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004022 ).count( Counter::AL, 3, 5 ).interact( 2 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2004023 ).count( Counter::AL, 3, 6 ).interact( 2 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1005928, { prompt( 15 ), rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( BanKob102 );
