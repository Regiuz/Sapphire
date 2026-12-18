#include "quest/QuestRoute.h"

using namespace Sapphire;

// Failure to Lunch
class SubSea112 : public ScriptAPI::QuestRoute
{
public:
  SubSea112() : QuestRoute( 65945 )
  {
    step( 0, Trigger::Talk, 1002233, { prompt( 0 ) } ).give( Counter::CL, 1 );
    step( 1, Trigger::Talk, 1002453, { dialogue( 1 ) } ).count( Counter::AH, 4, 1 ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 1002455, { dialogue( 2 ) } ).count( Counter::AH, 4, 2 ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2000762 ).interact( 6 ).count( Counter::AH, 4, 3 ).give( Counter::BH, 4 );
    step( 1, Trigger::Talk, 2000763 ).interact( 6 ).count( Counter::AH, 4, 4 ).give( Counter::BH, 4 );
    step( SeqFinish, Trigger::Talk, 1002233, { prompt( 5 ), rewards( 96 ) } );
  }
};

EXPOSE_SCRIPT( SubSea112 );
