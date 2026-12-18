#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Road to Zenith
class HeaVna324 : public ScriptAPI::QuestRoute
{
public:
  HeaVna324() : QuestRoute( 67161 )
  {
    step( 0, Trigger::Talk, 1012682, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Range, 5858517 ).ambush( 1, { 5864455, 5864456 } );
    step( 2, Trigger::Range, 5858515 ).ambush( 1, { 5864459, 5864460, 5864461 } );
    step( SeqFinish, Trigger::Talk, 1013202, { rewards( 17 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna324 );
