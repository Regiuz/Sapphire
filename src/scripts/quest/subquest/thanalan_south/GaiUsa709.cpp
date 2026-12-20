#include "quest/QuestRoute.h"

using namespace Sapphire;

// Big Trouble in Little Ala Mhigo
class GaiUsa709 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa709() : QuestRoute( 66318 )
  {
    step( 0, Trigger::Talk, 1006215, { prompt( 0 ), dialogue( 90, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 1006225, { dialogue( 2 ) } )
      .count( Counter::AH, 5 ).mark( Counter::AL ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 1007616, { dialogue( 3 ) } )
      .count( Counter::AH, 5 ).mark( Counter::BH ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 1007617, { dialogue( 4 ) } )
      .count( Counter::AH, 5 ).mark( Counter::BL ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 2001980, { dialogue( 5 ) } )
      .count( Counter::AH, 5 ).mark( Counter::CH ).interact( 1 ).mark( Counter::DL ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 2001981, { dialogue( 7 ) } )
      .count( Counter::AH, 5 ).mark( Counter::CL ).interact( 1 ).mark( Counter::DH ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 1007635, { dialogue( 9 ) } ).withoutProgress();
    step( 2, Trigger::Talk, 1006215, { prompt( 10 ), dialogue( 11 ) } );
    step( 2, Trigger::Talk, 1007635, { dialogue( 12 ) } ).withoutProgress();
    step( 3, Trigger::Talk, 1006230, { prompt( 13 ) } ).challenge( 58 );
    step( 3, Trigger::Talk, 1007635, { dialogue( 21 ) } ).withoutProgress();
    step( SeqFinish, Trigger::Talk, 1006215, { rewards( 22, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa709 );
