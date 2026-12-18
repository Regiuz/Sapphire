#include "quest/QuestRoute.h"

using namespace Sapphire;

// 新生祭の英雄賛歌
class FesAnv203 : public ScriptAPI::QuestRoute
{
public:
  FesAnv203() : QuestRoute( 67867 )
  {
    step( 0, Trigger::Talk, 1017488, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2007230, { dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 13 );
    step( SeqFinish, Trigger::Talk, 1017488, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( FesAnv203 );
