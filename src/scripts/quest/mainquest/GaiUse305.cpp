#include "quest/QuestRoute.h"

using namespace Sapphire;

// Revolution
class GaiUse305 : public ScriptAPI::QuestRoute
{
public:
  GaiUse305() : QuestRoute( 66982 )
  {
    step( 0, Trigger::Talk, 1004576, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1001821, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUse305 );
