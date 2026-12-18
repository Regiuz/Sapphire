#include "quest/QuestRoute.h"

using namespace Sapphire;

// 紅蓮祭の「火消しの戦士」
class FesSum205 : public ScriptAPI::QuestRoute
{
public:
  FesSum205() : QuestRoute( 67676 )
  {
    step( 0, Trigger::Talk, 1017201, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2007134, { dialogue( 3 ) } ).interact( 10 );
    step( 2, Trigger::Fate, 946 );
    step( SeqFinish, Trigger::Talk, 1017304, { rewards( 8, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( FesSum205 );
