#include "quest/QuestRoute.h"

using namespace Sapphire;

// Mind Games
class GaiUsb110 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb110() : QuestRoute( 66365 )
  {
    step( 0, Trigger::Talk, 1006287, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 166 ).when( 2155 ).count( Counter::AL, 3 );
    step( 1, Trigger::Kill, 169 ).when( 260 ).count( Counter::AL, 3 );
    step( 1, Trigger::Kill, 168 ).when( 252 ).count( Counter::AL, 3 );
    step( 2, Trigger::Emote, 1006736, { dialogue( 4 ) } ).when( 30 );
    step( SeqFinish, Trigger::Talk, 1006287, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb110 );
