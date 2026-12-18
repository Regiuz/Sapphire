#include "quest/QuestRoute.h"

using namespace Sapphire;

// What's Your Poison
class GaiUsa707 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa707() : QuestRoute( 66316 )
  {
    step( 0, Trigger::Talk, 1006227, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 2188 ).when( 1993 ).count( Counter::BH, 1 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006227, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa707 );
