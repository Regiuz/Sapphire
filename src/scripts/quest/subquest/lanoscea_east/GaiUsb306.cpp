#include "quest/QuestRoute.h"

using namespace Sapphire;

// Not My War
class GaiUsb306 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb306() : QuestRoute( 66383 )
  {
    step( 0, Trigger::Talk, 1006312, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 117 ).when( 352 ).count( Counter::BH, 4 ).give( Counter::BH, 4 );
    step( SeqFinish, Trigger::Talk, 1006312, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb306 );
