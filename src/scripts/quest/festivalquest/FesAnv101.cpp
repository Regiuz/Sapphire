#include "quest/QuestRoute.h"

using namespace Sapphire;

// A World Away
class FesAnv101 : public ScriptAPI::QuestRoute
{
public:
  FesAnv101() : QuestRoute( 67670 )
  {
    step( 0, Trigger::Talk, 1015713, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Fate, 911 ).anyTarget().give( Counter::BH, 1 );
    step( 1, Trigger::Fate, 912 ).anyTarget().give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1015713, { prompt( 4 ), dialogue( 5 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1015715, { prompt( 8 ), dialogue( 9 ) } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1015716, { prompt( 13 ), dialogue( 14 ) } ).give( Counter::BH, 1 );
    step( 5, Trigger::Talk, 1015717, { prompt( 23 ), dialogue( 24 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 6, Trigger::Talk, 1015718, { prompt( 34 ), dialogue( 35, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } )
      .give( Counter::BH, 1 )
      .give( Counter::BL, 1 );
    step( 7, Trigger::Talk, 1015714, { dialogue( 38 ) } );
    step( SeqFinish, Trigger::Talk, 1015691, { rewards( 46, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( FesAnv101 );
