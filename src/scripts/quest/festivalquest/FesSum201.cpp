#include "quest/QuestRoute.h"

using namespace Sapphire;

// 紅蓮祭の切り札
class FesSum201 : public ScriptAPI::QuestRoute
{
public:
  FesSum201() : QuestRoute( 67672 )
  {
    step( 0, Trigger::Talk, 1017297, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1017201, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2007133, { dialogue( 5, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 10 );
    step( SeqFinish, Trigger::Talk, 1017201, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( FesSum201 );
