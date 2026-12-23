#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ifrit Ain't Broke
class GaiUsd014 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd014() : QuestRoute( 66733 )
  {
    step( 0, Trigger::Talk, 1007478, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1004576, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 2003458, { dialogue( 4 ) } ).interact( 19 );
    awaitDuty( 3 );
    step( 4, Trigger::Territory, 146, { dialogue( 5, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1004576, { prompt( 6 ), dialogue( 7 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1007478, { prompt( 8 ), rewards( 9, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( GaiUsd014 );
