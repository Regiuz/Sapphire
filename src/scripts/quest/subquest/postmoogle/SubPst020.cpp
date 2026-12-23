#include "quest/QuestRoute.h"

using namespace Sapphire;

// Blues on Emerald Avenue
class SubPst020 : public ScriptAPI::QuestRoute
{
public:
  SubPst020() : QuestRoute( 65776 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1001285, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Talk, 2004847 ).interact( 1 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1001285, { prompt( 8 ), dialogue( 9, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1003908, { prompt( 10 ), dialogue( 11 ) } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1001679, { prompt( 14 ), dialogue( 15 ) } ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 1001285, { prompt( 19 ), dialogue( 20 ) } ).give( Counter::BH, 1 );
    step( 7, Trigger::Talk, 1010341, { prompt( 25 ), dialogue( 26 ) } ).give( Counter::BH, 1 );
    step( 8, Trigger::Talk, 1001285, { prompt( 30 ), dialogue( 31 ) } );
    step( 9, Trigger::Talk, 1010342, { dialogue( 35, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 10, Trigger::Talk, 1010346, { dialogue( 45 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1001285, { prompt( 55 ), rewards( 56 ) } );
  }
};

EXPOSE_SCRIPT( SubPst020 );
