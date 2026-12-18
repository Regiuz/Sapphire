#include "quest/QuestRoute.h"

using namespace Sapphire;

// Loam Maintenance
class SubSea055 : public ScriptAPI::QuestRoute
{
public:
  SubSea055() : QuestRoute( 66003 )
  {
    step( 0, Trigger::Talk, 1002627, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1002629, { dialogue( 1 ) } ).give( Counter::CH, 1 );
    step( 2, Trigger::Talk, 2001237 ).interact( 16 ).count( Counter::AH, 3, 1 ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 2001238 ).interact( 16 ).count( Counter::AH, 3, 2 ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 2001239 ).interact( 16 ).count( Counter::AH, 3, 3 ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1002631, { prompt( 5 ), rewards( 94 ) } );
  }
};

EXPOSE_SCRIPT( SubSea055 );
