#include "quest/QuestRoute.h"

using namespace Sapphire;

// Carline Memories
class SubPst001 : public ScriptAPI::QuestRoute
{
public:
  SubPst001() : QuestRoute( 67018 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1000100, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Talk, 2004268 ).interact( 1 ).count( Counter::AL, 2, 1 ).mark( Counter::CH ).give( Counter::BH, 4 );
    step( 2, Trigger::Talk, 2004269 ).interact( 1 ).count( Counter::AL, 2, 2 ).mark( Counter::CL ).give( Counter::BH, 4 );
    step( 2, Trigger::Talk, 2004266 ).interact( 1 ).count( Counter::BH, 2, 3 ).mark( Counter::DH ).give( Counter::BH, 4 );
    step( 2, Trigger::Talk, 2004267 ).interact( 1 ).count( Counter::BH, 2, 4 ).mark( Counter::DL ).give( Counter::BH, 4 );
    step( 3, Trigger::Talk, 1000100, { prompt( 14 ), dialogue( 15 ) } );
    step( 4, Trigger::Talk, 2004270, { dialogue( 17, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 13 );
    step( SeqFinish, Trigger::Talk, 1000100, { rewards( 19, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubPst001 );
