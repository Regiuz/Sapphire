#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Tall Drink of Aqua del Sol
class GaiUsb512 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb512() : QuestRoute( 66417 )
  {
    step( 0, Trigger::Talk, 1006367, { prompt( 0 ), dialogue( 1 ), dialogue( 2 ) } );
    step( 1, Trigger::Talk, 2002104, { dialogue( 3 ) } ).interact( 41 ).ambush( 1, { 4296986 } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1006367, { prompt( 4 ), dialogue( 5 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006672, { prompt( 6 ), rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb512 );
