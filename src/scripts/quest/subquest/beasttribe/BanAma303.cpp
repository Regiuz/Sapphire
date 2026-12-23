#include "quest/QuestRoute.h"

using namespace Sapphire;

// Raiding the Cache
class BanAma303 : public ScriptAPI::QuestRoute
{
public:
  BanAma303() : QuestRoute( 66780 )
  {
    step( 0, Trigger::Talk, 1005552, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003024 ).count( Counter::AL, 5, 1 ).interact( 16 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003025 ).count( Counter::AL, 5, 2 ).interact( 16 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003026 ).count( Counter::AL, 5, 3 ).interact( 16 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003027 ).count( Counter::AL, 5, 4 ).interact( 16 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003028 ).count( Counter::AL, 5, 5 ).interact( 16 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003029 ).count( Counter::AL, 5, 6 ).interact( 16 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003030 ).count( Counter::AL, 5, 7 ).interact( 16 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003031 ).count( Counter::AL, 5, 8 ).interact( 16 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( SeqFinish, Trigger::Talk, 1005552, { prompt( 19 ), rewards( 20 ) } );
  }
};

EXPOSE_SCRIPT( BanAma303 );
