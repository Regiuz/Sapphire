#include "quest/QuestRoute.h"

using namespace Sapphire;

// Thieves and Robbers
class GaiUsb811 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb811() : QuestRoute( 66456 )
  {
    step( 0, Trigger::Talk, 1006438, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Emote, 1006718, { dialogue( 3 ) } ).when( 12 );
    step( 2, Trigger::Talk, 2002153, { dialogue( 12 ) } ).interact( 3 ).ambush( 1, { 4293195, 4293196 } ).count( Counter::AH, 3, 1 );
    step( 2, Trigger::Talk, 2002154, { dialogue( 14 ) } ).interact( 2 ).ambush( 3, { 4293197, 4293198 } ).count( Counter::AH, 3, 2 );
    step( 2, Trigger::Talk, 2002155, { dialogue( 16 ) } ).interact( 2 ).ambush( 5, { 4293199, 4293200 } ).count( Counter::AH, 3, 3 );
    step( 3, Trigger::Talk, 1006718, { dialogue( 24 ) } );
    step( SeqFinish, Trigger::Talk, 1006438, { rewards( 31 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb811 );
