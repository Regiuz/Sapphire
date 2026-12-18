#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sinking Doesmaga
class ClsAcn300 : public ScriptAPI::QuestRoute
{
public:
  ClsAcn300() : QuestRoute( 65997 )
  {
    step( 0, Trigger::Talk, 1000909, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005251, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1005252, { prompt( 11 ), dialogue( 12 ) } );
    step( 3, Trigger::Talk, 1006273, { prompt( 20 ), dialogue( 21 ) } );
    step( 4, Trigger::Talk, 1005253, { prompt( 29 ), dialogue( 30 ) } );
    step( 5, Trigger::Talk, 1005254, { prompt( 38 ), dialogue( 39 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 6, Trigger::Talk, 1005229, { prompt( 47 ), prompt( 48 ) } ).give( Counter::BH, 1 );
    step( 7, Trigger::Talk, 1005235, { prompt( 55 ) } ).challenge( 53 );
    step( 8, Trigger::Talk, 1000909, { dialogue( 63 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1000909, { prompt( 67 ), rewards( 68 ) } );
  }
};

EXPOSE_SCRIPT( ClsAcn300 );
