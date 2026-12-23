#include "quest/QuestRoute.h"

using namespace Sapphire;

// Judgment Bolts and Lightning
class GaiUsd019 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd019() : QuestRoute( 67066 )
  {
    step( 0, Trigger::Talk, 1009294, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1000587, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 2004430, { dialogue( 4 ) } ).interact( 19 );
    awaitDuty( 3 );
    step( SeqFinish, Trigger::Talk, 1007478, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsd019 );
