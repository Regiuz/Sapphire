#include "quest/QuestRoute.h"

using namespace Sapphire;

// Thanks a Million
class SubSea105 : public ScriptAPI::QuestRoute
{
public:
  SubSea105() : QuestRoute( 65938 )
  {
    step( 0, Trigger::Talk, 1003239, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 2001255 ).interact( 1 ).ambush( 1, { 3927183, 3927184 } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1003244, { prompt( 6 ), rewards( 90 ) } );
  }
};

EXPOSE_SCRIPT( SubSea105 );
