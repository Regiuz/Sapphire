#include "quest/QuestRoute.h"

using namespace Sapphire;

// Changing of the Guard
class GaiUsb009 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb009() : QuestRoute( 66352 )
  {
    step( 0, Trigger::Talk, 1006279, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006280, { dialogue( 2 ) } ).count( Counter::AH, 3 ).mark( Counter::AL );
    step( 1, Trigger::Talk, 1006281, { dialogue( 3 ) } ).count( Counter::AH, 3 ).mark( Counter::BH );
    step( 1, Trigger::Talk, 1006282, { dialogue( 4 ) } ).count( Counter::AH, 3 ).mark( Counter::BL );
    step( SeqFinish, Trigger::Talk, 1006279, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb009 );
