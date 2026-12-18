#include "quest/QuestRoute.h"

using namespace Sapphire;

// For the Greater Good
class GaiUse409 : public ScriptAPI::QuestRoute
{
public:
  GaiUse409() : QuestRoute( 65613 )
  {
    step( 0, Trigger::Talk, 1009996, { prompt( 0 ), dialogue( 1, HIDE_HOTBAR | CONDITION_CUTSCENE ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 1009997, { dialogue( 5 ) } );
    step( 2, Trigger::Talk, 1010148, { dialogue( 8 ) } );
    step( 3, Trigger::Talk, 2004657, { dialogue( 12 ) } ).interact( 1 );
    step( 4, Trigger::Talk, 1010149, { dialogue( 13 ) } );
    step( 5, Trigger::Range, 5040702 ).ambush( 1, { 5040708, 5040710 } );
    step( 6, Trigger::Talk, 1010150, { dialogue( 30 ) } );
    step( 7, Trigger::Talk, 1010151, { dialogue( 36 ) } );
    step( SeqFinish, Trigger::Talk, 1010191, { rewards( 41 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse409 );
