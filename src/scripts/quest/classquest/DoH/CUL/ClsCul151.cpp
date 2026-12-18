#include "quest/QuestRoute.h"

using namespace Sapphire;

// On a Skewer Tip
class ClsCul151 : public ScriptAPI::QuestRoute
{
public:
  ClsCul151() : QuestRoute( 65794 )
  {
    step( 0, Trigger::Talk, 1000947, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1000950, { dialogue( 1 ) } );
    step( 2, Trigger::Talk, 1000965, { dialogue( 2 ) } );
    step( 3, Trigger::Talk, 1000965, { prompt( 3 ), dialogue( 4 ) } ).deliver( { { 4642, 1 } } );
    step( SeqFinish, Trigger::Talk, 1000947, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( ClsCul151 );
