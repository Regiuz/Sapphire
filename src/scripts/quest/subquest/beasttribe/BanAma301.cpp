#include "quest/QuestRoute.h"

using namespace Sapphire;

// Elite Beating
class BanAma301 : public ScriptAPI::QuestRoute
{
public:
  BanAma301() : QuestRoute( 66778 )
  {
    step( 0, Trigger::Talk, 1005552, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 739 ).when( 1837 ).count( Counter::BH, 3 );
    step( 1, Trigger::Kill, 741 ).when( 1838 ).count( Counter::BL, 3 );
    step( SeqFinish, Trigger::Talk, 1005552, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( BanAma301 );
