#include "quest/QuestRoute.h"

using namespace Sapphire;

// Leaving Moghome
class HeaVna323 : public ScriptAPI::QuestRoute
{
public:
  HeaVna323() : QuestRoute( 67160 )
  {
    step( 0, Trigger::Talk, 1012078, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012664, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1013589, { dialogue( 13 ) } );
    step( SeqFinish, Trigger::Talk, 1012682, { rewards( 25 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna323 );
