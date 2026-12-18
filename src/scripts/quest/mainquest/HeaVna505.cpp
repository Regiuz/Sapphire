#include "quest/QuestRoute.h"

using namespace Sapphire;

// Black and the White
class HeaVna505 : public ScriptAPI::QuestRoute
{
public:
  HeaVna505() : QuestRoute( 67182 )
  {
    step( 0, Trigger::Talk, 1013096, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1013123, { dialogue( 2 ) } );
    step( 2, Trigger::Emote, 1012070, { dialogue( 9 ) } ).when( 5 );
    step( SeqFinish, Trigger::Talk, 1014570, { rewards( 15 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna505 );
