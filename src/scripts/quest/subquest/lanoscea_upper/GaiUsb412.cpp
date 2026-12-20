#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Adventure of the Fainting Goldsmith
class GaiUsb412 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb412() : QuestRoute( 66404 )
  {
    step( 0, Trigger::Talk, 1006332, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 3 );
    step( 1, Trigger::Emote, 1006695, { dialogue( 3 ) } ).when( 28 ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1006695, { dialogue( 4, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 1006695, { dialogue( 5 ) } ).give( Counter::BH, 2 );
    step( 3, Trigger::Talk, 1006695, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 1006695, { dialogue( 7 ) } ).give( Counter::BH, 1 );
    step( 4, Trigger::Talk, 1006695, { dialogue( 8, NONE ) } ).withoutProgress();
    step( 4, Trigger::UseItem, 1006695, { dialogue( 9 ) } );
    step( SeqFinish, Trigger::Talk, 1006332, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb412 );
