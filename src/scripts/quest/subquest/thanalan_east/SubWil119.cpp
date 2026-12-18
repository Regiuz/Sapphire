#include "quest/QuestRoute.h"

using namespace Sapphire;

// Honoring the Dead
class SubWil119 : public ScriptAPI::QuestRoute
{
public:
  SubWil119() : QuestRoute( 66165 )
  {
    step( 0, Trigger::Talk, 1003937, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 2001418 )
      .interact( 1 )
      .count( Counter::AH, 1 )
      .ambush( 1, { 3982707, 3982708 } )
      .give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1003946, { prompt( 7 ), dialogue( 8 ) } );
    step( SeqFinish, Trigger::Talk, 1003937, { rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( SubWil119 );
