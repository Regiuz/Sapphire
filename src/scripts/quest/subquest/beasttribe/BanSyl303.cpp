#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sympathy for the Sentinel
class BanSyl303 : public ScriptAPI::QuestRoute
{
public:
  BanSyl303() : QuestRoute( 66815 )
  {
    step( 0, Trigger::Talk, 1005563, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 24 ).when( 163 ).count( Counter::BH, 3 ).give( Counter::DL, 3 );
    step( 2, Trigger::Talk, 2003105 ).interact( 16 ).count( Counter::AH, 3, 1 ).collect( Counter::EH ).give( Counter::BH, 3 ).give( Counter::BL, 3 );
    step( 2, Trigger::Talk, 2003106 ).interact( 16 ).count( Counter::AH, 3, 2 ).collect( Counter::EH ).give( Counter::BH, 3 ).give( Counter::BL, 3 );
    step( 2, Trigger::Talk, 2003107 ).interact( 16 ).count( Counter::AH, 3, 3 ).collect( Counter::EH ).give( Counter::BH, 3 ).give( Counter::BL, 3 ).ambush( 11, { 4520687 } );
    step( 2, Trigger::Talk, 2003108 ).interact( 16 ).count( Counter::AH, 3, 4 ).collect( Counter::EH ).give( Counter::BH, 3 ).give( Counter::BL, 3 );
    step( 2, Trigger::Talk, 2003109 ).interact( 16 ).count( Counter::AH, 3, 5 ).collect( Counter::EH ).give( Counter::BH, 3 ).give( Counter::BL, 3 );
    step( 2, Trigger::Talk, 2003110 ).interact( 16 ).count( Counter::AH, 3, 6 ).collect( Counter::EH ).give( Counter::BH, 3 ).give( Counter::BL, 3 ).ambush( 14, { 4520689 } );
    step( SeqFinish, Trigger::Talk, 1005563, { prompt( 16 ), rewards( 17 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl303 );
