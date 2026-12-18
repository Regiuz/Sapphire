#include "quest/QuestRoute.h"

using namespace Sapphire;

// Trial by Wind
class ClsCnj997 : public ScriptAPI::QuestRoute
{
public:
  ClsCnj997() : QuestRoute( 65683 )
  {
    step( 0, Trigger::Talk, 1000692, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1000767, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2001229, { dialogue( 3 ) } ).interact( 1 ).ambush( 1, { 3768148 } );
    step( 3, Trigger::Talk, 1000767, { dialogue( 6 ) } );
    step( 4, Trigger::Talk, 2001230, { prompt( 8 ) } ).interact( 1 ).challenge( 54 );
    step( 5, Trigger::Talk, 1000767, { dialogue( 9 ) } );
    step( SeqFinish, Trigger::Talk, 1000692, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( ClsCnj997 );
