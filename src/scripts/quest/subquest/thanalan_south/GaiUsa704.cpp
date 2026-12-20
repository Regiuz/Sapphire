#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Bear and the Young'uns' Cares
class GaiUsa704 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa704() : QuestRoute( 66313 )
  {
    step( 0, Trigger::Talk, 1006215, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006221, { dialogue( 2 ) } ).count( Counter::AH, 4 ).mark( Counter::AL );
    step( 1, Trigger::Talk, 1006222, { dialogue( 3 ) } ).count( Counter::AH, 4 ).mark( Counter::BH );
    step( 1, Trigger::Talk, 1006223, { dialogue( 4 ) } ).count( Counter::AH, 4 ).mark( Counter::BL );
    step( 1, Trigger::Talk, 1006224, { dialogue( 5 ) } ).count( Counter::AH, 4 ).mark( Counter::CH );
    step( SeqFinish, Trigger::Talk, 1006215, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa704 );
