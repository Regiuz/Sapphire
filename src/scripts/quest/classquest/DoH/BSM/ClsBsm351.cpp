#include "quest/QuestRoute.h"

using namespace Sapphire;

// Set Faezahr to Stun
class ClsBsm351 : public ScriptAPI::QuestRoute
{
public:
  ClsBsm351() : QuestRoute( 65835 )
  {
    step( 0, Trigger::Talk, 1000997, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1001005, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1001005, { prompt( 3 ), rewards( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).deliver( { { 1778, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsBsm351 );
