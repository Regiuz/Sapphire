#include "quest/QuestRoute.h"

using namespace Sapphire;

// Lions for Lambs
class FesNyr101 : public ScriptAPI::QuestRoute
{
public:
  FesNyr101() : QuestRoute( 65788 )
  {
    step( 0, Trigger::Talk, 1010714, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1010715, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1001204, { prompt( 3 ), dialogue( 4 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1010725, { prompt( 11 ), rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( FesNyr101 );
