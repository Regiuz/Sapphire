#include "quest/QuestRoute.h"

using namespace Sapphire;

// Serendipity Now
class ClsGld300 : public ScriptAPI::QuestRoute
{
public:
  ClsGld300() : QuestRoute( 66153 )
  {
    step( 0, Trigger::Talk, 1004093, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1004093, { prompt( 1 ), dialogue( 2 ) } )
      .give( Counter::BH, 1 )
      .deliver( { { 4218, 1, true } }, true );
    step( 2, Trigger::Talk, 1004098, { prompt( 3 ), dialogue( 4 ) } )
      .give( Counter::BH, 1 )
      .deliver( { { 4218, 1, true } } );
    step( SeqFinish, Trigger::Talk, 1004093, { prompt( 6 ), rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( ClsGld300 );
