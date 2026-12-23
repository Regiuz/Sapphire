#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Past Is a Story We Never Tell
class SubPst014 : public ScriptAPI::QuestRoute
{
public:
  SubPst014() : QuestRoute( 67110 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1009754, { prompt( 2 ), dialogue( 3 ) } ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 2004581 ).interact( 41 ).ambush( 1, { 5101553 } ).count( Counter::AH, 2, 1 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2004582 ).interact( 41 ).ambush( 2, { 5101554 } ).count( Counter::AH, 2, 2 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2004845, { dialogue( 15, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 41 ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1009755, { prompt( 16 ), dialogue( 17 ) } );
    step( 5, Trigger::Talk, 1009756, { dialogue( 18 ) } ).give( Counter::BH, 1 );
    step( 6, Trigger::Talk, 1009754, { prompt( 19 ), dialogue( 20 ) } );
    step( 7, Trigger::Talk, 1009758, { dialogue( 21 ) } );
    step( 8, Trigger::Talk, 2004846 ).interact( 1 ).ambush( 1, { 5101566, 5101567, 5101568 } ).countDefeats( Counter::AL, 1 );
    step( 9, Trigger::Talk, 1009760, { dialogue( 31 ) } );
    step( SeqFinish, Trigger::Talk, 1009760, { rewards( 36 ) } );
  }
};

EXPOSE_SCRIPT( SubPst014 );
