#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Simple Gift
class GaiUsa401 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa401() : QuestRoute( 66279 )
  {
    step( 0, Trigger::Talk, 1000590, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1000576, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa401 );
