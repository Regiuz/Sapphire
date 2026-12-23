#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Shell to Scry On
class BanAma101 : public ScriptAPI::QuestRoute
{
public:
  BanAma101() : QuestRoute( 66758 )
  {
    step( 0, Trigger::Talk, 1005550, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 358 ).when( 243 ).count( Counter::CH, 1 ).give( Counter::BH, 2 ).give( Counter::BL, 1 );
    step( 1, Trigger::Kill, 134 ).when( 912 ).count( Counter::BL, 2 ).give( Counter::BH, 2 ).give( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1005550, { prompt( 3 ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( BanAma101 );
