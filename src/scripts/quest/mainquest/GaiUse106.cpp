#include "quest/QuestRoute.h"

using namespace Sapphire;

// Laying the Foundation
class GaiUse106 : public ScriptAPI::QuestRoute
{
public:
  GaiUse106() : QuestRoute( 66716 )
  {
    step( 0, Trigger::Talk, 1006693, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1006530, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse106 );
