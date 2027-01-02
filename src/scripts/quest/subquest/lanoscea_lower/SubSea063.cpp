#include "quest/QuestRoute.h"

using namespace Sapphire;

// Cry Me a Liver
class SubSea063 : public ScriptAPI::QuestRoute
{
public:
  SubSea063() : QuestRoute( 66011 )
  {
    step( 0, Trigger::Talk, 1002605, { prompt( 0 ) } );
    step( 1, Trigger::Kill, 313 ).count( Counter::AL, 3 ).collect( Counter::BH ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1002605, { dialogue( 1 ) } ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1002571, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( SubSea063 );
