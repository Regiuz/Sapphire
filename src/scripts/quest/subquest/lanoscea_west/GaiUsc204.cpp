#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sweet Somethings
class GaiUsc204 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc204() : QuestRoute( 66499 )
  {
    step( 0, Trigger::Talk, 1006503, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006506, { dialogue( 2 ) } ).count( Counter::AL, 3, 1 );
    step( 1, Trigger::Talk, 1007639, { dialogue( 3 ) } ).count( Counter::AL, 3, 2 );
    step( 1, Trigger::Talk, 1006505, { dialogue( 4 ) } ).count( Counter::AL, 3, 3 );
    step( SeqFinish, Trigger::Talk, 1006503, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc204 );
