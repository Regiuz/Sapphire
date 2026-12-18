#include "quest/QuestRoute.h"

using namespace Sapphire;

// Back and Fourth
class GaiUse402 : public ScriptAPI::QuestRoute
{
public:
  GaiUse402() : QuestRoute( 65589 )
  {
    step( 0, Trigger::Talk, 1009961, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010078, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1009962, { dialogue( 4 ) } );
    step( 3, Trigger::Range, 5045803, { dialogue( 12 ) } ).ambush( 1, { 5045805, 5045806, 5045807 } );
    step( 4, Trigger::Range, 5045922 ).count( Counter::AL, 3, 1 ).ambush( 1, { 5045957, 5045960, 5045961 } );
    step( 4, Trigger::Range, 5046024 ).count( Counter::AL, 3, 2 ).ambush( 4, { 5046029, 5046030, 5046031 } );
    step( 4, Trigger::Range, 5046034 ).count( Counter::AL, 3, 3 ).ambush( 17, { 5046037, 5046039, 5046040, 5046042, 5046043 } );
    step( 5, Trigger::Talk, 1009112, { dialogue( 34 ) } );
    step( SeqFinish, Trigger::Talk, 1010078, { rewards( 40 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse402 );
