#include "quest/QuestRoute.h"

using namespace Sapphire;

// Mogmug's Trial
class HeaVna320 : public ScriptAPI::QuestRoute
{
public:
  HeaVna320() : QuestRoute( 67157 )
  {
    step( 0, Trigger::Talk, 1012080, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Range, 5864420 ).ambush( 1, { 5864425, 5864426, 5937954 } );
    step( SeqFinish, Trigger::Talk, 1012080, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna320 );
