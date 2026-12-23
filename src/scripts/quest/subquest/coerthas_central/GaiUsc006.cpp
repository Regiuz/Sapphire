#include "quest/QuestRoute.h"

using namespace Sapphire;

// Physician, Find Yourself
class GaiUsc006 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc006() : QuestRoute( 66479 )
  {
    step( 0, Trigger::Talk, 1006442, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006474, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1006475, { dialogue( 3, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 1006475, { dialogue( 4 ) } );
    step( 3, Trigger::Talk, 1007636, { dialogue( 5 ) } ).ambush( 1, { 4298775, 4298776 } );
    step( 4, Trigger::Talk, 1007636, { dialogue( 6 ) } );
    step( SeqFinish, Trigger::Talk, 1006442, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc006 );
