#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Trickster of the Toll
class GaiUsc511 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc511() : QuestRoute( 66535 )
  {
    step( 0, Trigger::Talk, 1006542, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002214 ).interact( 1 ).count( Counter::AH, 8, 1 ).collect( Counter::EL ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002215 ).interact( 1 ).count( Counter::AH, 8, 2 ).collect( Counter::EL ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002216 ).interact( 1 ).count( Counter::AH, 8, 3 ).collect( Counter::EL ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002217 ).interact( 1 ).count( Counter::AH, 8, 4 ).collect( Counter::EL ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002218 ).interact( 1 ).count( Counter::AH, 8, 5 ).collect( Counter::EL ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002219 ).interact( 1 ).count( Counter::AH, 8, 6 ).collect( Counter::EL ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002220 ).interact( 1 ).count( Counter::AH, 8, 7 ).collect( Counter::EL ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002221 ).interact( 1 ).count( Counter::AH, 8, 8 ).collect( Counter::EL ).give( Counter::BH, 8 );
    step( SeqFinish, Trigger::Talk, 1006542, { prompt( 18 ), rewards( 19 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc511 );
