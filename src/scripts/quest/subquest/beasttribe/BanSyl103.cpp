#include "quest/QuestRoute.h"

using namespace Sapphire;

// Gourd Grief
class BanSyl103 : public ScriptAPI::QuestRoute
{
public:
  BanSyl103() : QuestRoute( 66795 )
  {
    step( 0, Trigger::Talk, 1005561, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003067 ).count( Counter::AL, 5, 1 ).interact( 1 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003068 ).count( Counter::AL, 5, 2 ).interact( 1 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003069 ).count( Counter::AL, 5, 3 ).interact( 1 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003070 ).count( Counter::AL, 5, 4 ).interact( 1 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003071 ).count( Counter::AL, 5, 5 ).interact( 1 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003072 ).count( Counter::AL, 5, 6 ).interact( 1 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003073 ).count( Counter::AL, 5, 7 ).interact( 1 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003074 ).count( Counter::AL, 5, 8 ).interact( 1 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( SeqFinish, Trigger::Talk, 1005561, { prompt( 19 ), rewards( 20 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl103 );
