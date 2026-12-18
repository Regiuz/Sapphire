#include "quest/QuestRoute.h"

using namespace Sapphire;

// Gifts for the Outcasts
class HeaVna311 : public ScriptAPI::QuestRoute
{
public:
  HeaVna311() : QuestRoute( 67148 )
  {
    step( 0, Trigger::Talk, 1012628, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011916, { dialogue( 4 ) } );
    step( 2, Trigger::Kill, 4467 ).count( Counter::AL, 3 );
    step( SeqFinish, Trigger::Talk, 1012629, { prompt( 6 ), rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna311 );
