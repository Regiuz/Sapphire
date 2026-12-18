#include "quest/QuestRoute.h"

using namespace Sapphire;

// Egg-hunting We Will Go (Ul'dah)
class FesEst003 : public ScriptAPI::QuestRoute
{
public:
  FesEst003() : QuestRoute( 66952 )
  {
    step( 0, Trigger::Talk, 1007902, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1007900, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( FesEst003 );
