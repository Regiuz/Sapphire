#include "quest/QuestRoute.h"

using namespace Sapphire;

// With the Utmost Care
class GaiUsc105 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc105() : QuestRoute( 66492 )
  {
    step( 0, Trigger::Talk, 1006495, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 1, Trigger::Talk, 2002327, { dialogue( 2 ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2002327, { dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 2002501, { dialogue( 4 ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002501, { dialogue( 5 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1006495, { prompt( 6 ), dialogue( 7 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006493, { prompt( 8 ), rewards( 9 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc105 );
