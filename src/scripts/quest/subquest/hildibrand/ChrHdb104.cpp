#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Immaculate Deception
class ChrHdb104 : public ScriptAPI::QuestRoute
{
public:
  ChrHdb104() : QuestRoute( 66743 )
  {
    step( 0, Trigger::Talk, 1005721, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1005722, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1003939, { dialogue( 4 ) } ).count( Counter::AH, 3, 1 );
    step( 2, Trigger::Talk, 1003940, { dialogue( 5 ) } ).count( Counter::AH, 3, 2 );
    step( 2, Trigger::Talk, 1004042, { dialogue( 6 ) } ).count( Counter::AH, 3, 3 );
    step( 3, Trigger::Talk, 1005724, { dialogue( 13, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 4, Trigger::Talk, 1005727, { dialogue( 21 ) } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1005727, { dialogue( 28, NONE ) } ).withoutProgress();
    step( 5, Trigger::UseItem, 1005727, { dialogue( 29 ) } );
    step( 6, Trigger::Talk, 1005727, { dialogue( 35 ) } ).interact( 31 );
    step( 7, Trigger::Talk, 1005727, { dialogue( 40 ) } ).interact( 32 );
    step( 8, Trigger::Talk, 1005727, { dialogue( 45 ) } ).interact( 33 );
    step( 9, Trigger::Talk, 1005727, { dialogue( 50 ) } ).interact( 33 );
    step( 10, Trigger::Talk, 2003004 ).count( Counter::AH, 3, 1 ).interact( 6 ).mark( Counter::CH ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 10, Trigger::Talk, 2003005 ).count( Counter::AH, 3, 2 ).interact( 7 ).mark( Counter::DH ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 10, Trigger::Talk, 2003006 ).count( Counter::AH, 3, 3 ).interact( 8 ).mark( Counter::CL ).give( Counter::BH, 1 ).give( Counter::BL, 1 ).give( Counter::CH, 1 );
    step( 11, Trigger::Talk, 1005730, { prompt( 64 ), dialogue( 65, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( SeqFinish, Trigger::Talk, 1005731, { rewards( 69, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ChrHdb104 );
