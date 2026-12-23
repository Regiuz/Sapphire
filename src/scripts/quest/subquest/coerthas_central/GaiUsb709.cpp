#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Forest for the Trees
class GaiUsb709 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb709() : QuestRoute( 66440 )
  {
    step( 0, Trigger::Talk, 1006403, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002132, { dialogue( 3 ) } ).interact( 3 ).ambush( 1, { 4292793, 4292794 } ).countDefeats( Counter::AL, 0 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006403, { prompt( 4 ), rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb709 );
