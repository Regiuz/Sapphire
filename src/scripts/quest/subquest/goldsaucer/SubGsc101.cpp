#include "quest/QuestRoute.h"

using namespace Sapphire;

// So You Want to Be a Jockey
class SubGsc101 : public ScriptAPI::QuestRoute
{
public:
  SubGsc101() : QuestRoute( 65972 )
  {
    step( 0, Trigger::Talk, 1010464, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1010472, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( SubGsc101 );
