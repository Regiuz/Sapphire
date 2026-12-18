#include "quest/QuestRoute.h"

using namespace Sapphire;

// Bloodlines
class HeaVna409 : public ScriptAPI::QuestRoute
{
public:
  HeaVna409() : QuestRoute( 67532 )
  {
    step( 0, Trigger::Talk, 1011192, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013340, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1013260, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna409 );
