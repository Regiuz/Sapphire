#include "quest/QuestRoute.h"

using namespace Sapphire;

// Why So Sirius
class SubCts002 : public ScriptAPI::QuestRoute
{
public:
  SubCts002() : QuestRoute( 66745 )
  {
    step( 0, Trigger::Talk, 1005525, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1005398, { rewards( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubCts002 );
