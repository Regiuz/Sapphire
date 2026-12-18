#include "quest/QuestRoute.h"

using namespace Sapphire;

// Kobolds and Indigents
class SubSea066 : public ScriptAPI::QuestRoute
{
public:
  SubSea066() : QuestRoute( 66014 )
  {
    step( 0, Trigger::Talk, 1002591, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1002678, { dialogue( 1 ) } );
    step( 2, Trigger::Talk, 2001489 )
      .interact( 16 )
      .ambush( 1, { 4014174, 4014176, 4014178 } )
      .give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1002678, { dialogue( 7 ) } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1002591, { prompt( 10 ), dialogue( 11 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1002571, { rewards( 15 ) } );
  }
};

EXPOSE_SCRIPT( SubSea066 );
