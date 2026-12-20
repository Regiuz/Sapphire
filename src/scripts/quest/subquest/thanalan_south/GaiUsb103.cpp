#include "quest/QuestRoute.h"

using namespace Sapphire;

// When the Worm Turns
class GaiUsb103 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb103() : QuestRoute( 66358 )
  {
    step( 0, Trigger::Talk, 1004917, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 356 ).when( 307 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2002046, { dialogue( 2 ) } ).interact( 1 ).withoutProgress();
    step( 2, Trigger::UseItem, 2002046 );
    step( 3, Trigger::Talk, 2002576, { dialogue( 5 ) } ).interact( 10 ).ambush( 1, { 4293190 } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1004917, { prompt( 8 ), rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb103 );
