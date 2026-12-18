#include "quest/QuestRoute.h"

using namespace Sapphire;

// Kobolds Ahoy
class SubSea074 : public ScriptAPI::QuestRoute
{
public:
  SubSea074() : QuestRoute( 66022 )
  {
    step( 0, Trigger::Talk, 1002653, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1002657, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1002658, { dialogue( 3 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1002119, { prompt( 4 ), dialogue( 5 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1002626, { rewards( 6 ) } );
  }
};

EXPOSE_SCRIPT( SubSea074 );
