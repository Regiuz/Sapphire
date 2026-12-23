#include "quest/QuestRoute.h"

using namespace Sapphire;

// Legacy of Allag
class GaiUsd201 : public ScriptAPI::QuestRoute
{
public:
  GaiUsd201() : QuestRoute( 66735 )
  {
    step( 0, Trigger::Talk, 1007753, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006725, { dialogue( 2, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), dialogue( 3, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ), dialogue( 4, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
    step( 2, Trigger::Talk, 1006725, { dialogue( 6 ) } );
    step( 3, Trigger::Fate, 599 ).count( Counter::AL, 1 ).collect( Counter::BL ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 3, Trigger::Fate, 578 ).count( Counter::BH, 1 ).collect( Counter::CH ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 4, Trigger::Talk, 1006725, { prompt( 7 ), dialogue( 8 ) } );
    step( 5, Trigger::Fate, 558 ).count( Counter::AL, 1 ).collect( Counter::BL ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 5, Trigger::Fate, 508 ).count( Counter::BH, 1 ).collect( Counter::CH ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1006725, { prompt( 9 ), rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsd201 );
