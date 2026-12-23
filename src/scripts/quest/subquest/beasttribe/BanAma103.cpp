#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Sappy Ending
class BanAma103 : public ScriptAPI::QuestRoute
{
public:
  BanAma103() : QuestRoute( 66760 )
  {
    step( 0, Trigger::Talk, 1005550, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002979 ).count( Counter::AL, 4, 1 ).interact( 32 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2002980 ).count( Counter::AL, 4, 2 ).interact( 32 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2002981 ).count( Counter::AL, 4, 3 ).interact( 32 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2002982 ).count( Counter::AL, 4, 4 ).interact( 32 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2002983 ).count( Counter::AL, 4, 5 ).interact( 32 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2002984 ).count( Counter::AL, 4, 6 ).interact( 32 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2002985 ).count( Counter::AL, 4, 7 ).interact( 32 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2002986 ).count( Counter::AL, 4, 8 ).interact( 32 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( SeqFinish, Trigger::Talk, 1005550, { prompt( 19 ), rewards( 20 ) } );
  }
};

EXPOSE_SCRIPT( BanAma103 );
