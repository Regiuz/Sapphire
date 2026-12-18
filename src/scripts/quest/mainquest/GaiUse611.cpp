#include "quest/QuestRoute.h"

using namespace Sapphire;

// Where We Are Needed
class GaiUse611 : public ScriptAPI::QuestRoute
{
public:
  GaiUse611() : QuestRoute( 65959 )
  {
    step( 0, Trigger::Talk, 1010897, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011615, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1010984, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1010985, { dialogue( 5 ) } );
    step( 4, Trigger::Talk, 2005065 ).interact( 56 ).ambush( 1, { 5607525, 5607526, 5607527 } );
    step( 5, Trigger::Talk, 1010985, { dialogue( 14 ) } );
    step( 6, Trigger::Talk, 1010986, { dialogue( 16 ) } );
    step( 7, Trigger::Talk, 2005066 ).interact( 56 ).ambush( 1, { 5607530, 5607531, 5607534 } );
    step( 8, Trigger::Talk, 1010986, { dialogue( 25 ) } );
    step( 9, Trigger::Talk, 1010987, { dialogue( 27 ) } );
    step( 10, Trigger::Talk, 2005067 ).interact( 56 ).ambush( 1, { 5607537, 5607538, 5607540, 5607541, 5607542 } );
    step( 11, Trigger::Talk, 1010987, { dialogue( 40 ) } );
    step( SeqFinish, Trigger::Talk, 1010984, { rewards( 42 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse611 );
