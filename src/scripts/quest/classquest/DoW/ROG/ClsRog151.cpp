#include "quest/QuestRoute.h"

using namespace Sapphire;

// Slave to the Code
class ClsRog151 : public ScriptAPI::QuestRoute
{
public:
  ClsRog151() : QuestRoute( 65681 )
  {
    step( 0, Trigger::Talk, 1010218, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010228, { prompt( 3 ) } ).interact( 35 ).challenge( 92 );
    step( SeqFinish, Trigger::Talk, 1009943, { dialogue( 8 ), dialogue( 9, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( ClsRog151 );
