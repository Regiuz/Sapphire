#include "quest/QuestRoute.h"

using namespace Sapphire;

// 新生祭の目玉公演
class FesAnv202 : public ScriptAPI::QuestRoute
{
public:
  FesAnv202() : QuestRoute( 67866 )
  {
    step( 0, Trigger::Talk, 1017488, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1017521, { dialogue( 2 ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1017488, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( FesAnv202 );
