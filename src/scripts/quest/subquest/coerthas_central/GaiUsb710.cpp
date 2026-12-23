#include "quest/QuestRoute.h"

using namespace Sapphire;

// Stand and Quiver
class GaiUsb710 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb710() : QuestRoute( 66441 )
  {
    step( 0, Trigger::Talk, 1006403, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006404, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb710 );
