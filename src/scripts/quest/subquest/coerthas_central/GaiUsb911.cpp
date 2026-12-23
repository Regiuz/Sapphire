#include "quest/QuestRoute.h"

using namespace Sapphire;

// An Augury of Innocence
class GaiUsb911 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb911() : QuestRoute( 66470 )
  {
    step( 0, Trigger::Talk, 1006458, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006459, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1006458, { prompt( 3 ), dialogue( 4 ) } );
    step( SeqFinish, Trigger::Talk, 1006459, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb911 );
