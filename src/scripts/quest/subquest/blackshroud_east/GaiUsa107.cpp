#include "quest/QuestRoute.h"

using namespace Sapphire;

// Buzz Kill
class GaiUsa107 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa107() : QuestRoute( 66257 )
  {
    step( 0, Trigger::Talk, 1006190, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2000711, { dialogue( 3 ) } )
      .interact( 12 ).ambush( 1, { 3721323, 3862554, 3862557, 3862558 } );
    step( SeqFinish, Trigger::Talk, 1006190, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa107 );
