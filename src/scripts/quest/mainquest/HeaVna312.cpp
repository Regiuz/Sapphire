#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Nonmind
class HeaVna312 : public ScriptAPI::QuestRoute
{
public:
  HeaVna312() : QuestRoute( 67149 )
  {
    step( 0, Trigger::Talk, 1012629, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1012671, { dialogue( 4 ) } );
    step( SeqFinish, Trigger::Talk, 1011928, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna312 );
