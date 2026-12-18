#include "quest/QuestRoute.h"

using namespace Sapphire;

// Friendlier Skies
class GaiUsa503 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa503() : QuestRoute( 66291 )
  {
    step( 0, Trigger::Talk, 1006210, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006196, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa503 );
