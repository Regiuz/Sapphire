#include "quest/QuestRoute.h"

using namespace Sapphire;

// How Low Can You Go
class BanKob002 : public ScriptAPI::QuestRoute
{
public:
  BanKob002() : QuestRoute( 66857 )
  {
    step( 0, Trigger::Talk, 1005927, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003713 ).count( Counter::AL, 4, 1 ).interact( 3 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2003714 ).count( Counter::AL, 4, 2 ).interact( 3 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2003715 ).count( Counter::AL, 4, 3 ).interact( 3 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2003716 ).count( Counter::AL, 4, 4 ).interact( 3 ).collect( Counter::BH ).give( Counter::BH, 4 );
    step( 2, Trigger::Talk, 1005927, { prompt( 11 ), dialogue( 12 ) } );
    step( 3, Trigger::Talk, 2003717, { dialogue( 14, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 12 );
    step( 4, Trigger::Talk, 1005927, { dialogue( 16, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1005927, { rewards( 17 ) } );
  }
};

EXPOSE_SCRIPT( BanKob002 );
