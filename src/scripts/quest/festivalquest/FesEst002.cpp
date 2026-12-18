#include "quest/QuestRoute.h"

using namespace Sapphire;

// Egg-hunting We Will Go (Limsa Lominsa)
class FesEst002 : public ScriptAPI::QuestRoute
{
public:
  FesEst002() : QuestRoute( 66951 )
  {
    step( 0, Trigger::Talk, 1007901, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1007900, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( FesEst002 );
