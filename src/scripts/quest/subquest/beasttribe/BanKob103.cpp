#include "quest/QuestRoute.h"

using namespace Sapphire;

// Finger Licking Good
class BanKob103 : public ScriptAPI::QuestRoute
{
public:
  BanKob103() : QuestRoute( 66863 )
  {
    step( 0, Trigger::Talk, 1005928, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 327 ).when( 270 ).count( Counter::BH, 3 ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1005932, { prompt( 3 ), dialogue( 4 ) } );
    step( SeqFinish, Trigger::Talk, 1005928, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( BanKob103 );
