#include "quest/QuestRoute.h"

using namespace Sapphire;

// Representing the Representative
class GaiUsc202 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc202() : QuestRoute( 66497 )
  {
    step( 0, Trigger::Talk, 1006497, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006502, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1006497, { dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1006502, { dialogue( 4 ) } ).withoutProgress();
    step( 3, Trigger::Talk, 1006501, { prompt( 5 ), dialogue( 6 ) } );
    step( 3, Trigger::Talk, 1006502, { dialogue( 7 ) } ).withoutProgress();
    step( SeqFinish, Trigger::Talk, 1006497, { prompt( 8 ), rewards( 9 ) } );
    step( SeqFinish, Trigger::Talk, 1006501, { dialogue( 10 ) } ).withoutProgress();
  }
};

EXPOSE_SCRIPT( GaiUsc202 );
