#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Eyes Have It
class GaiUsb109 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb109() : QuestRoute( 66364 )
  {
    step( 0, Trigger::Talk, 1006296, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Emote, 1006297, { dialogue( 3 ) } ).when( 3 ).count( Counter::AH, 6, 1 );
    step( 1, Trigger::Emote, 1006298, { dialogue( 6 ) } ).when( 3 ).count( Counter::AH, 6, 2 );
    step( 1, Trigger::Emote, 1006299, { dialogue( 9 ) } ).when( 3 ).count( Counter::AH, 6, 3 );
    step( 1, Trigger::Emote, 1006300, { dialogue( 12 ) } ).when( 3 ).count( Counter::AH, 6, 4 );
    step( 1, Trigger::Emote, 1006301, { dialogue( 15 ) } ).when( 3 ).count( Counter::AH, 6, 5 );
    step( 1, Trigger::Emote, 1006302, { dialogue( 18 ) } ).when( 3 ).count( Counter::AH, 6, 6 );
    step( SeqFinish, Trigger::Talk, 1006296, { rewards( 20 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb109 );
