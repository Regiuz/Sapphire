#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Lead Starling
class FesPdy203 : public ScriptAPI::QuestRoute
{
public:
  FesPdy203() : QuestRoute( 67759 )
  {
    step( 0, Trigger::Talk, 1016356, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1016412, { prompt( 2 ), dialogue( 3 ) } )
      .count( Counter::AH, 2, 1 )
      .deliver( { { 13741, 1 } } );
    step( 1, Trigger::Talk, 1016413, { prompt( 5 ), dialogue( 6 ) } )
      .count( Counter::AH, 2, 2 )
      .deliver( { { 13741, 1 } } );
    step( SeqFinish, Trigger::Talk, 1016356, { rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( FesPdy203 );
