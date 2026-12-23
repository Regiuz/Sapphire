#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sebastian vs. the Ogre
class GaiUsb706 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb706() : QuestRoute( 66437 )
  {
    step( 0, Trigger::Talk, 1006401, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1007571, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 1007571, { dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2002125, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002125, { dialogue( 5 ) } );
    step( 3, Trigger::Talk, 2002571, { dialogue( 7 ) } ).interact( 12 ).ambush( 1, { 4291561 } );
    step( 4, Trigger::Talk, 2002686, { dialogue( 10 ) } ).interact( 16 );
    step( SeqFinish, Trigger::Talk, 1006401, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb706 );
