#include "quest/QuestRoute.h"

using namespace Sapphire;

// As You Wish
class GaiUsb315 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb315() : QuestRoute( 66392 )
  {
    step( 0, Trigger::Talk, 1006266, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002083, { dialogue( 2 ) } ).count( Counter::AH, 3 ).mark( Counter::AL ).interact( 30 );
    step( 1, Trigger::Talk, 2002084, { dialogue( 4 ) } ).count( Counter::AH, 3 ).mark( Counter::BH ).interact( 30 );
    step( 1, Trigger::Talk, 2002085, { dialogue( 6 ) } ).count( Counter::AH, 3 ).mark( Counter::BL ).interact( 30 );
    step( SeqFinish, Trigger::Talk, 1006341, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb315 );
