#include "quest/QuestRoute.h"

using namespace Sapphire;

// You Can't Take It with You
class GaiUsb503 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb503() : QuestRoute( 66408 )
  {
    step( 0, Trigger::Talk, 1006672, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006357, { dialogue( 2 ) } ).count( Counter::AL, 1, 1 ).mark( Counter::BL ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 1001679, { dialogue( 3 ) } ).count( Counter::BH, 1, 2 ).mark( Counter::CH ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1006672, { prompt( 4 ), dialogue( 5, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::AH, 1 );
    step( SeqFinish, Trigger::Talk, 1003958, { prompt( 6 ), rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb503 );
