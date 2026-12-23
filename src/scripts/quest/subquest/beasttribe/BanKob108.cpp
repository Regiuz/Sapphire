#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ill-gotten Gains
class BanKob108 : public ScriptAPI::QuestRoute
{
public:
  BanKob108() : QuestRoute( 66868 )
  {
    step( 0, Trigger::Talk, 1005928, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003553 ).count( Counter::AL, 3, 1 ).interact( 1 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2003554 ).count( Counter::AL, 3, 2 ).interact( 1 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2003555 ).count( Counter::AL, 3, 3 ).interact( 1 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2003556 ).count( Counter::AL, 3, 4 ).interact( 1 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2003557 ).count( Counter::AL, 3, 5 ).interact( 1 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1005928, { prompt( 13 ), rewards( 14 ) } );
  }
};

EXPOSE_SCRIPT( BanKob108 );
