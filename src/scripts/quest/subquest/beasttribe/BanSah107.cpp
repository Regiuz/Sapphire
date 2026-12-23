#include "quest/QuestRoute.h"

using namespace Sapphire;

// Violence of the Clams
class BanSah107 : public ScriptAPI::QuestRoute
{
public:
  BanSah107() : QuestRoute( 66921 )
  {
    step( 0, Trigger::Talk, 1005938, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003845 ).interact( 6 ).count( Counter::AL, 5, 1 ).collect( Counter::BH ).give( Counter::BH, 5 ).ambush( 9, { 4632492 } );
    step( 1, Trigger::Talk, 2003846 ).interact( 6 ).count( Counter::AL, 5, 2 ).collect( Counter::BH ).give( Counter::BH, 5 ).ambush( 10, { 4632493 } );
    step( 1, Trigger::Talk, 2003847 ).interact( 6 ).count( Counter::AL, 5, 3 ).collect( Counter::BH ).give( Counter::BH, 5 ).ambush( 11, { 4632494 } );
    step( 1, Trigger::Talk, 2003848 ).interact( 6 ).count( Counter::AL, 5, 4 ).collect( Counter::BH ).give( Counter::BH, 5 ).ambush( 12, { 4632495 } );
    step( 1, Trigger::Talk, 2003853 ).interact( 6 ).count( Counter::AL, 5, 5 ).collect( Counter::BH ).give( Counter::BH, 5 ).ambush( 13, { 4632496 } );
    step( 1, Trigger::Talk, 2003854 ).interact( 6 ).count( Counter::AL, 5, 6 ).collect( Counter::BH ).give( Counter::BH, 5 ).ambush( 14, { 4632497 } );
    step( 1, Trigger::Talk, 2003855 ).interact( 6 ).count( Counter::AL, 5, 7 ).collect( Counter::BH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 1005946, { dialogue( 16 ), dialogue( 17, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).travel( 138, 4629125, true );
    step( SeqFinish, Trigger::Talk, 1005938, { prompt( 34 ), rewards( 35 ) } );
  }
};

EXPOSE_SCRIPT( BanSah107 );
