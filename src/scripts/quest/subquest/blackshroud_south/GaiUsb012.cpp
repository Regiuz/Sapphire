#include "quest/QuestRoute.h"

using namespace Sapphire;

// Trial by Turtle
class GaiUsb012 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb012() : QuestRoute( 66355 )
  {
    step( 0, Trigger::Talk, 1006279, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002646, { dialogue( 3 ) } ).interact( 1 ).ambush( 1, { 4292977 } );
    step( 2, Trigger::Talk, 2002574, { dialogue( 5 ) } ).interact( 1 ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1006279, { prompt( 10 ), dialogue( 11 ) } );
    step( SeqFinish, Trigger::Talk, 1004917, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb012 );
