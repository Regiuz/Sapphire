#include "quest/QuestRoute.h"

using namespace Sapphire;

// Prickly Patients
class GaiUsa507 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa507() : QuestRoute( 66295 )
  {
    step( 0, Trigger::Talk, 1006211, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006216, { dialogue( 2 ) } );
    step( 2, Trigger::Kill, 176 ).when( 286 ).count( Counter::BH, 5 );
    step( 3, Trigger::Talk, 1006211, { prompt( 3 ), dialogue( 4 ) } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1006212, { prompt( 5 ), dialogue( 6 ) } ).count( Counter::AL, 3, 1 );
    step( 4, Trigger::Talk, 1006213, { prompt( 7 ), dialogue( 8 ) } ).count( Counter::AL, 3, 2 );
    step( 4, Trigger::Talk, 1006214, { prompt( 9 ), dialogue( 10 ) } ).count( Counter::AL, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1006211, { rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa507 );
