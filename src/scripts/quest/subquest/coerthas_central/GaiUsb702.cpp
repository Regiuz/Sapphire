#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Talk of Coerthas
class GaiUsb702 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb702() : QuestRoute( 66433 )
  {
    step( 0, Trigger::Talk, 1006384, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006395, { dialogue( 2 ) } ).count( Counter::AL, 1 );
    step( 1, Trigger::Talk, 1006396, { dialogue( 3 ) } ).count( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1006377, { dialogue( 4 ) } ).count( Counter::BL, 1 );
    step( SeqFinish, Trigger::Talk, 1006384, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb702 );
