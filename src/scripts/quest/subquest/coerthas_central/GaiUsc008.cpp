#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Bone Collector
class GaiUsc008 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc008() : QuestRoute( 66481 )
  {
    step( 0, Trigger::Talk, 1006478, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002179, { dialogue( 3 ) } ).interact( 32 ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006478, { prompt( 4 ), rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc008 );
