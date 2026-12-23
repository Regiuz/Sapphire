#include "quest/QuestRoute.h"

using namespace Sapphire;

// Martial Perfection
class BanAma005 : public ScriptAPI::QuestRoute
{
public:
  BanAma005() : QuestRoute( 66757 )
  {
    step( 0, Trigger::Talk, 1005552, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005553, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1005552, { dialogue( 3 ) } );
    step( 3, Trigger::Talk, 1008371, { dialogue( 4 ) } );
    step( 4, Trigger::Talk, 2002978 ).interact( 12 ).ambush( 1, { 4508701 } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 2002976, { dialogue( 7, NONE ) } ).withoutProgress();
    step( 5, Trigger::UseItem, 2002976, { dialogue( 9, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 6, Trigger::Kill, 2453 ).when( 1878 ).count( Counter::AL, 3 );
    step( 7, Trigger::Talk, 2002977, { dialogue( 15, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 1 );
    step( 8, Trigger::Talk, 1005553, { dialogue( 19, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1004576, { rewards( 20 ) } );
  }
};

EXPOSE_SCRIPT( BanAma005 );
