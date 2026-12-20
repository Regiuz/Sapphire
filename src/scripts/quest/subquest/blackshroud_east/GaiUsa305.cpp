#include "quest/QuestRoute.h"

using namespace Sapphire;

// Like Fine Wine
class GaiUsa305 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa305() : QuestRoute( 66273 )
  {
    step( 0, Trigger::Talk, 1006193, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1000590, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa305 );
