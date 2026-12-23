#include "quest/QuestRoute.h"

using namespace Sapphire;

// Zombies Are People Too
class GaiUsc710 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc710() : QuestRoute( 66558 )
  {
    step( 0, Trigger::Talk, 1004914, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006603, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1004914, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1006604, { dialogue( 5 ) } );
    step( 4, Trigger::Talk, 1004914, { dialogue( 7 ) } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 2002245, { dialogue( 10, NONE ) } ).withoutProgress();
    step( 5, Trigger::UseItem, 2002245, { dialogue( 11 ) } );
    step( 6, Trigger::Talk, 1006605, { dialogue( 14 ) } );
    step( SeqFinish, Trigger::Talk, 1004914, { rewards( 17 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc710 );
