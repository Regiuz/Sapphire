#include "quest/QuestRoute.h"

using namespace Sapphire;

// It Tolls for Us
class GaiUsc005 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc005() : QuestRoute( 66478 )
  {
    step( 0, Trigger::Talk, 1006473, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006445, { dialogue( 2 ) } ).count( Counter::AH, 5, 1 ).collect( Counter::DH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 1006451, { dialogue( 3 ) } ).count( Counter::AH, 5, 2 ).collect( Counter::DH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2002176 ).interact( 1 ).count( Counter::AH, 5, 3 ).collect( Counter::DH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2002177 ).interact( 1 ).count( Counter::AH, 5, 4 ).collect( Counter::DH ).give( Counter::BH, 5 );
    step( 1, Trigger::Talk, 2002178 ).interact( 1 ).count( Counter::AH, 5, 5 ).collect( Counter::DH ).give( Counter::BH, 5 );
    step( 2, Trigger::Talk, 1007565, { prompt( 10 ), dialogue( 11 ) } );
    step( SeqFinish, Trigger::Talk, 1006473, { rewards( 12 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc005 );
