#include "quest/QuestRoute.h"

using namespace Sapphire;

// Watching the Spawn
class BanSah004 : public ScriptAPI::QuestRoute
{
public:
  BanSah004() : QuestRoute( 66913 )
  {
    step( 0, Trigger::Talk, 1005937, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 1005940, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1008902, { prompt( 3 ), dialogue( 4 ) } ).count( Counter::AL, 3, 1 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1008903, { prompt( 6 ), dialogue( 7 ) } ).count( Counter::AL, 3, 2 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1008904, { prompt( 9 ), dialogue( 10 ) } ).count( Counter::AL, 3, 3 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1005940, { prompt( 15 ), dialogue( 16 ) } );
    step( 4, Trigger::Talk, 2003989, { dialogue( 24, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 10 );
    step( 2, Trigger::Talk, 1005946, { dialogue( 13 ), dialogue( 14, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).travel( 138, 4629125, true );
    step( SeqFinish, Trigger::Talk, 1005937, { dialogue( 26, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), rewards( 27 ) } );
  }
};

EXPOSE_SCRIPT( BanSah004 );
