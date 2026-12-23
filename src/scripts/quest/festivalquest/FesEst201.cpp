#include "quest/QuestRoute.h"

using namespace Sapphire;

// Jihli Dreams of Egg Hunts
class FesEst201 : public ScriptAPI::QuestRoute
{
public:
  FesEst201() : QuestRoute( 67664 )
  {
    step( 0, Trigger::Talk, 1016894, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1016895, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesEst201 );
