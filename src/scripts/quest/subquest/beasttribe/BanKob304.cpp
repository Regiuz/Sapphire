#include "quest/QuestRoute.h"

using namespace Sapphire;

// Genius at Work
class BanKob304 : public ScriptAPI::QuestRoute
{
public:
  BanKob304() : QuestRoute( 66903 )
  {
    step( 0, Trigger::Talk, 1005930, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003752 ).count( Counter::AL, 5, 1 ).interact( 2 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003753 ).count( Counter::AL, 5, 2 ).interact( 2 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003754 ).count( Counter::AL, 5, 3 ).interact( 2 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003755 ).count( Counter::AL, 5, 4 ).interact( 2 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2003756 ).count( Counter::AL, 5, 5 ).interact( 2 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 2, Trigger::Talk, 1005932, { prompt( 13 ), dialogue( 14 ) } );
    step( SeqFinish, Trigger::Talk, 1005930, { rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( BanKob304 );
