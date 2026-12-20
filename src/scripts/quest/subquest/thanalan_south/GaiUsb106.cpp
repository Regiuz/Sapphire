#include "quest/QuestRoute.h"

using namespace Sapphire;

// Tools of Office
class GaiUsb106 : public ScriptAPI::QuestRoute
{
public:
  GaiUsb106() : QuestRoute( 66361 )
  {
    step( 0, Trigger::Talk, 1006288, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 42 ).when( 285 ).count( Counter::BH, 6 ).give( Counter::BH, 6 );
    step( SeqFinish, Trigger::Talk, 1006288, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsb106 );
