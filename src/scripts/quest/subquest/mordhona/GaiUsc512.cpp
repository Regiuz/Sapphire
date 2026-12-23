#include "quest/QuestRoute.h"

using namespace Sapphire;

// Heart of Cermet
class GaiUsc512 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc512() : QuestRoute( 66536 )
  {
    step( 0, Trigger::Talk, 1006544, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002222 ).interact( 1 ).count( Counter::AH, 8, 1 ).collect( Counter::EL ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002223 ).interact( 1 ).count( Counter::AH, 8, 2 ).collect( Counter::EL ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002224 ).interact( 1 ).count( Counter::AH, 8, 3 ).collect( Counter::EL ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002225 ).interact( 1 ).count( Counter::AH, 8, 4 ).collect( Counter::EL ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002226 ).interact( 1 ).count( Counter::AH, 8, 5 ).collect( Counter::EL ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002227 ).interact( 1 ).count( Counter::AH, 8, 6 ).collect( Counter::EL ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002228 ).interact( 1 ).count( Counter::AH, 8, 7 ).collect( Counter::EL ).give( Counter::BH, 8 );
    step( 1, Trigger::Talk, 2002229 ).interact( 1 ).count( Counter::AH, 8, 8 ).collect( Counter::EL ).give( Counter::BH, 8 );
    step( 2, Trigger::Talk, 1006549, { prompt( 18 ), dialogue( 19 ) } ).give( Counter::BH, 8 );
    step( SeqFinish, Trigger::Talk, 1006544, { prompt( 20 ), rewards( 21 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc512 );
