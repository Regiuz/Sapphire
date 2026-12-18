#include "quest/QuestRoute.h"

using namespace Sapphire;

// On a Wing and a Prayer
class SubSea154 : public ScriptAPI::QuestRoute
{
public:
  SubSea154() : QuestRoute( 66681 )
  {
    step( 0, Trigger::Talk, 1003393, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 38 ).when( 363 ).count( Counter::BH, 5 ).give( Counter::BH, 5 );
    step( SeqFinish, Trigger::Talk, 1003393, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( SubSea154 );
