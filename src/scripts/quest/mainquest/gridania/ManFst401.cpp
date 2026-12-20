#include "quest/QuestRoute.h"

using namespace Sapphire;

// Eyes on Me
class ManFst401 : public ScriptAPI::QuestRoute
{
public:
  ManFst401() : QuestRoute( 66054 )
  {
    step( 0, Trigger::Talk, 1006672, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002105, { dialogue( 3 ) } ).interact( 3 ).ambush( 1, { 4296987 } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1006672, { dialogue( 4 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006355, { prompt( 5 ), rewards( 6 ), dialogue( 7, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ManFst401 );
