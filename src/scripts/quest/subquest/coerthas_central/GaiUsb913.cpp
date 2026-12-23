#include "quest/QuestRoute.h"

using namespace Sapphire;

// The King Rat Must Die
class GaiUsb913 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb913() : QuestRoute( 66472 )
  {
    step( 0, Trigger::Talk, 1006460, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002166, { dialogue( 3 ) } ).interact( 3 ).ambush( 1, { 4293236, 4293237, 4293238 } ).count( Counter::AH, 3, 1 );
    step( 1, Trigger::Talk, 2002167, { dialogue( 5 ) } ).interact( 3 ).ambush( 4, { 4293239, 4293240, 4293241 } ).count( Counter::AH, 3, 2 );
    step( 1, Trigger::Talk, 2002168, { dialogue( 7 ) } ).interact( 3 ).ambush( 17, { 4293242, 4293243, 4293244 } ).count( Counter::AH, 3, 3 );
    step( 2, Trigger::Talk, 1006460, { dialogue( 8 ) } );
    step( 3, Trigger::Talk, 2002169, { dialogue( 10 ) } ).interact( 3 ).ambush( 1, { 4293246 } );
    step( SeqFinish, Trigger::Talk, 1006460, { rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb913 );
