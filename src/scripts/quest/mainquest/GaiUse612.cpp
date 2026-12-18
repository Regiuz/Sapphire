#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Least Among Us
class GaiUse612 : public ScriptAPI::QuestRoute
{
public:
  GaiUse612() : QuestRoute( 65960 )
  {
    step( 0, Trigger::Talk, 1010984, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010988, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2005068 ).interact( 56 );
    step( SeqFinish, Trigger::Talk, 1010897, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse612 );
