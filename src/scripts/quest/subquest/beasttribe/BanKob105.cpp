#include "quest/QuestRoute.h"

using namespace Sapphire;

// Mothers of All Bombs
class BanKob105 : public ScriptAPI::QuestRoute
{
public:
  BanKob105() : QuestRoute( 66865 )
  {
    step( 0, Trigger::Talk, 1005928, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Range, 4619024 ).count( Counter::AH, 3, 1 ).ambush( 9, { 4619037 } ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Range, 4619025 ).count( Counter::AH, 3, 2 ).ambush( 10, { 4619041 } ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Range, 4619026 ).count( Counter::AH, 3, 3 ).ambush( 11, { 4619043 } ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Range, 4619027 ).count( Counter::AH, 3, 4 ).ambush( 12, { 4619044 } ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Range, 4619028 ).count( Counter::AH, 3, 5 ).ambush( 13, { 4619045 } ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Range, 4619029 ).count( Counter::AH, 3, 6 ).ambush( 14, { 4619046 } ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( 1, Trigger::Range, 4619030 ).count( Counter::AH, 3, 7 ).ambush( 15, { 4619048 } ).collect( Counter::EH ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1005928, { prompt( 24 ), rewards( 25 ) } );
  }
};

EXPOSE_SCRIPT( BanKob105 );
