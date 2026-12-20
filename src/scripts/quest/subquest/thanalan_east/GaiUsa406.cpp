#include "quest/QuestRoute.h"

using namespace Sapphire;

// Highbridge Times
class GaiUsa406 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa406() : QuestRoute( 66284 )
  {
    step( 0, Trigger::Talk, 1006196, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006204, { dialogue( 2 ) } ).count( Counter::AH, 3 ).mark( Counter::AL );
    step( 1, Trigger::Talk, 1006205, { dialogue( 4 ) } ).count( Counter::AH, 3 ).mark( Counter::BH );
    step( 1, Trigger::Talk, 1006206, { dialogue( 6 ) } ).count( Counter::AH, 3 ).mark( Counter::BL );
    step( SeqFinish, Trigger::Talk, 1006196, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa406 );
