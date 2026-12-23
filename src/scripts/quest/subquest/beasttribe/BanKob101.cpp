#include "quest/QuestRoute.h"

using namespace Sapphire;

// Rubbish for Refuse
class BanKob101 : public ScriptAPI::QuestRoute
{
public:
  BanKob101() : QuestRoute( 66861 )
  {
    step( 0, Trigger::Talk, 1005928, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003769 ).count( Counter::AL, 3, 1 ).interact( 7 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2003770 ).count( Counter::AL, 3, 2 ).interact( 7 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2003771 ).count( Counter::AL, 3, 3 ).interact( 7 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2003772 ).count( Counter::AL, 3, 4 ).interact( 7 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2003773 ).count( Counter::AL, 3, 5 ).interact( 7 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1007957, { prompt( 13 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1005928, { prompt( 16 ), rewards( 17 ) } );
  }
};

EXPOSE_SCRIPT( BanKob101 );
