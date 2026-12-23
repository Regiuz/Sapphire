#include "quest/QuestRoute.h"

using namespace Sapphire;

// Too Many Enemies
class GaiUsb708 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb708() : QuestRoute( 66439 )
  {
    step( 0, Trigger::Talk, 1006403, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Range, 4292757, { dialogue( 2 ) } ).ambush( 1, { 4292758, 4293100 } ).countDefeats( Counter::AL, 0 );
    step( SeqFinish, Trigger::Talk, 1006403, { rewards( 13 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb708 );
