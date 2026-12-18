#include "quest/QuestRoute.h"

using namespace Sapphire;

// Flowers for Aerghaemr
class SubSea164 : public ScriptAPI::QuestRoute
{
public:
  SubSea164() : QuestRoute( 66686 )
  {
    step( 0, Trigger::Talk, 1003438, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1003475, { prompt( 2 ), dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::UseItem, 2002554, { dialogue( 4 ) } );
    step( SeqFinish, Trigger::Talk, 1003475, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubSea164 );
