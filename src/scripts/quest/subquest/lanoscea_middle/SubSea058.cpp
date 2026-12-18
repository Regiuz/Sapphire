#include "quest/QuestRoute.h"

using namespace Sapphire;

// Yarzon, Yarzoff
class SubSea058 : public ScriptAPI::QuestRoute
{
public:
  SubSea058() : QuestRoute( 66006 )
  {
    step( 0, Trigger::Talk, 1002119, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 2001240 ).interact( 2 ).count( Counter::AH, 3, 1 ).ambush( 1, { 3929271, 3929272 } );
    step( 1, Trigger::Talk, 2001241 ).interact( 2 ).count( Counter::AH, 3, 2 ).ambush( 3, { 3929274, 3929275 } );
    step( 1, Trigger::Talk, 2001242 ).interact( 2 ).count( Counter::AH, 3, 3 ).ambush( 5, { 3929277, 3929278 } );
    step( SeqFinish, Trigger::Talk, 1002119, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( SubSea058 );
