#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Reluctant Researcher
class GaiUsc203 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc203() : QuestRoute( 66498 )
  {
    step( 0, Trigger::Talk, 1006497, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1007640, { dialogue( 2 ) } ).travel( 138, 4264587 );
    step( 2, Trigger::Talk, 1007540, { dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1006497, { dialogue( 4 ) } ).withoutProgress();
    step( 2, Trigger::Talk, 1007640, { prompt( 5 ) } ).travel( 138, 4264587, true );
    step( SeqFinish, Trigger::Talk, 1006503, { prompt( 6 ), rewards( 7 ) } );
    step( SeqFinish, Trigger::Talk, 1007640, { prompt( 8 ) } ).travel( 138, 4264587, true );
  }
};

EXPOSE_SCRIPT( GaiUsc203 );
