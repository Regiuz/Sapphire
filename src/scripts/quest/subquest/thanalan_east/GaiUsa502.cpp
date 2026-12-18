#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Perils of Pilgrimage
class GaiUsa502 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa502() : QuestRoute( 66290 )
  {
    step( 0, Trigger::Talk, 1006210, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 181 ).when( 281 ).count( Counter::AL, 4 );
    step( SeqFinish, Trigger::Talk, 1006210, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa502 );
