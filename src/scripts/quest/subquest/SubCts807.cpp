#include "quest/QuestRoute.h"

using namespace Sapphire;

// Submission Impossible
class SubCts807 : public ScriptAPI::QuestRoute
{
public:
  SubCts807() : QuestRoute( 66958 )
  {
    step( 0, Trigger::Talk, 1006969, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1001304, { prompt( 2 ), dialogue( 3 ) } );
    step( SeqFinish, Trigger::Talk, 1006969, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( SubCts807 );
