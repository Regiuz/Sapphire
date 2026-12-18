#include "quest/QuestRoute.h"

using namespace Sapphire;

// From Thigh to Neck
class ClsArm051 : public ScriptAPI::QuestRoute
{
public:
  ClsArm051() : QuestRoute( 65811 )
  {
    step( 0, Trigger::Talk, 1001000, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1001000, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 2226, 3 } } );
  }
};

EXPOSE_SCRIPT( ClsArm051 );
