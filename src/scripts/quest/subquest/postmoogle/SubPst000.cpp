#include "quest/QuestRoute.h"

using namespace Sapphire;

// Of Errant Epistles
class SubPst000 : public ScriptAPI::QuestRoute
{
public:
  SubPst000() : QuestRoute( 67017 )
  {
    step( 0, Trigger::Talk, 1006550, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1003596, { prompt( 2 ), rewards( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubPst000 );
