#include "quest/QuestRoute.h"

using namespace Sapphire;

// Beneath the Mask
class ChrHdb503 : public ScriptAPI::QuestRoute
{
public:
  ChrHdb503() : QuestRoute( 66028 )
  {
    step( 0, Trigger::Talk, 1011691, { prompt( 0 ), dialogue( 1, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 1, Trigger::Talk, 2005164, { dialogue( 5 ) } ).interact( 1 );
    step( 2, Trigger::Talk, 2005165, { dialogue( 10 ) } ).interact( 1 );
    step( 3, Trigger::Talk, 2005166, { dialogue( 15 ), dialogue( 16, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).interact( 1 ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1011697, { dialogue( 22 ) } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1011694, { dialogue( 27 ) } ).count( Counter::AL, 3, 1 ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1011693, { dialogue( 29 ) } ).count( Counter::AL, 3, 2 ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1011695, { dialogue( 31 ) } ).count( Counter::AL, 3, 3 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1011697, { rewards( 35, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( ChrHdb503 );
