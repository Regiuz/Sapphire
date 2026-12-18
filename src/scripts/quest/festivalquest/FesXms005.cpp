#include "quest/QuestRoute.h"

using namespace Sapphire;

// Starlight Savings
class FesXms005 : public ScriptAPI::QuestRoute
{
public:
  FesXms005() : QuestRoute( 65787 )
  {
    step( 0, Trigger::Talk, 1010740, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2005017, { dialogue( 3 ) } ).interact( 53 ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1010740, { prompt( 8 ), dialogue( 9 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 3, Trigger::Talk, 1010777, { prompt( 10 ), dialogue( 11 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1010740, { prompt( 15 ), rewards( 16 ) } );
  }
};

EXPOSE_SCRIPT( FesXms005 );
