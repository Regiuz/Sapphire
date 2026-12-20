#include "quest/QuestRoute.h"

using namespace Sapphire;

// Nix That
class GaiUsb005 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb005() : QuestRoute( 66348 )
  {
    step( 0, Trigger::Talk, 1006266, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2002035, { dialogue( 2 ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002035, { dialogue( 3 ) } );
    step( 2, Trigger::Talk, 2002639, { dialogue( 5 ) } ).interact( 12 ).ambush( 1, { 4292674 } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006266, { prompt( 8 ), rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb005 );
