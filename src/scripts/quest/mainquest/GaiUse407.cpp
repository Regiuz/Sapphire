#include "quest/QuestRoute.h"

using namespace Sapphire;

// First Blood
class GaiUse407 : public ScriptAPI::QuestRoute
{
public:
  GaiUse407() : QuestRoute( 65610 )
  {
    step( 0, Trigger::Talk, 1006444, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Range, 5099943 ).ambush( 1, { 5034793, 5034794, 5034795, 5034803, 5034804 } );
    step( 2, Trigger::Talk, 2005002, { dialogue( 13 ) } ).interact( 1 );
    step( SeqFinish, Trigger::Talk, 1006444, { prompt( 21 ), rewards( 22 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse407 );
