#include "quest/QuestRoute.h"

using namespace Sapphire;

// Egg-hunting We Will Go (Gridania)
class FesEst001 : public ScriptAPI::QuestRoute
{
public:
  FesEst001() : QuestRoute( 66950 )
  {
    step( 0, Trigger::Talk, 1007900, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1007900, { rewards( 3 ) } ).wear( 2659, 4 );
  }
};

EXPOSE_SCRIPT( FesEst001 );
