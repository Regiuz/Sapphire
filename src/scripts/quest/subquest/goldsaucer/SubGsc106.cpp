#include "quest/QuestRoute.h"

using namespace Sapphire;

// Like Sire Like Fledgling
class SubGsc106 : public ScriptAPI::QuestRoute
{
public:
  SubGsc106() : QuestRoute( 66112 )
  {
    step( 0, Trigger::Talk, 1011030, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1010472, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubGsc106 );
