#include "quest/QuestRoute.h"

using namespace Sapphire;

// Don't Let the Cat out of the Bag
class GaiUsb407 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb407() : QuestRoute( 66399 )
  {
    step( 0, Trigger::Talk, 1006331, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Capture, 2269 ).count( Counter::BL, 1 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006331, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb407 );
