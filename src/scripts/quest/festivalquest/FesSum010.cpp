#include "quest/QuestRoute.h"

using namespace Sapphire;

// Remember Me This Moonfire Faire
class FesSum010 : public ScriptAPI::QuestRoute
{
public:
  FesSum010() : QuestRoute( 67079 )
  {
    step( 0, Trigger::Talk, 1009242, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009470, { dialogue( 3 ) } ).wear( 2970, 4, 2967 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1009469, { dialogue( 6 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1009242, { prompt( 9 ), rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( FesSum010 );
