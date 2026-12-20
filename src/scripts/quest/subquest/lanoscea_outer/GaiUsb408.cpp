#include "quest/QuestRoute.h"

using namespace Sapphire;

// Looking for Trouble
class GaiUsb408 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb408() : QuestRoute( 66400 )
  {
    step( 0, Trigger::Talk, 1006325, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002090, { dialogue( 3 ) } ).interact( 12 ).count( Counter::AH, 3, 1 ).ambush( 1, { 4294757 } );
    step( 1, Trigger::Talk, 2002091, { dialogue( 5 ) } ).interact( 12 ).count( Counter::AH, 3, 2 ).ambush( 2, { 4294759 } );
    step( 1, Trigger::Talk, 2002092, { dialogue( 7 ) } ).interact( 12 ).count( Counter::AH, 3, 3 ).ambush( 3, { 4294760 } );
    step( SeqFinish, Trigger::Talk, 1006325, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb408 );
