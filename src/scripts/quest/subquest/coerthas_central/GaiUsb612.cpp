#include "quest/QuestRoute.h"

using namespace Sapphire;

// I'd Rather Be Cannon Fodder
class GaiUsb612 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb612() : QuestRoute( 66430 )
  {
    step( 0, Trigger::Talk, 1006386, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002122, { dialogue( 7 ) } ).interact( 1 ).ambush( 1, { 4291307 } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006386, { prompt( 10 ), rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb612 );
