#include "quest/QuestRoute.h"

using namespace Sapphire;

// Simply the Hest
class SubWil154 : public ScriptAPI::QuestRoute
{
public:
  SubWil154() : QuestRoute( 65594 )
  {
    step( 0, Trigger::Talk, 1001796, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1004743, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubWil154 );
