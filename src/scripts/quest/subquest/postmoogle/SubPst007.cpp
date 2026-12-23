#include "quest/QuestRoute.h"

using namespace Sapphire;

// Stroking the Haft
class SubPst007 : public ScriptAPI::QuestRoute
{
public:
  SubPst007() : QuestRoute( 67069 )
  {
    step( 0, Trigger::Talk, 1009153, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1009271, { prompt( 2 ), dialogue( 3 ) } );
    step( 2, Trigger::Talk, 1009272, { dialogue( 5 ) } ).count( Counter::AL, 1 );
    step( 2, Trigger::Talk, 1009273, { dialogue( 6 ) } ).count( Counter::BH, 1 );
    step( 3, Trigger::Range, 4757348, { dialogue( 8 ) } );
    step( SeqFinish, Trigger::Talk, 1009369, { rewards( 12, FADE_OUT | CONDITION_CUTSCENE | HIDE_UI ) } );
  }
};

EXPOSE_SCRIPT( SubPst007 );
