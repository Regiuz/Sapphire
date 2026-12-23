#include "quest/QuestRoute.h"

using namespace Sapphire;

// Rite Where It Hurts
class BanAma201 : public ScriptAPI::QuestRoute
{
public:
  BanAma201() : QuestRoute( 66768 )
  {
    step( 0, Trigger::Talk, 1005551, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 742 ).when( 1879 ).count( Counter::BL, 2 ).give( Counter::BH, 2 ).give( Counter::BL, 2 );
    step( 1, Trigger::Kill, 740 ).when( 1880 ).count( Counter::CH, 2 ).give( Counter::BH, 2 ).give( Counter::BL, 2 );
    step( SeqFinish, Trigger::Talk, 1005551, { prompt( 3 ), rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( BanAma201 );
