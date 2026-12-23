#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Sly Salvages
class BanKob206 : public ScriptAPI::QuestRoute
{
public:
  BanKob206() : QuestRoute( 66876 )
  {
    step( 0, Trigger::Talk, 1005929, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1005960, { dialogue( 2 ) } ).give( Counter::DL, 1 );
    step( 2, Trigger::Range, 4621121 ).count( Counter::AH, 4, 1 ).ambush( 9, { 4621108 } ).give( Counter::BH, 1 );
    step( 2, Trigger::Range, 4621122 ).count( Counter::AH, 4, 2 ).ambush( 10, { 4621109 } ).give( Counter::BH, 1 );
    step( 2, Trigger::Range, 4621123 ).count( Counter::AH, 4, 3 ).ambush( 11, { 4621110 } ).give( Counter::BH, 1 );
    step( 2, Trigger::Range, 4621124 ).count( Counter::AH, 4, 4 ).ambush( 12, { 4621111 } ).give( Counter::BH, 1 );
    step( 2, Trigger::Range, 4621125 ).count( Counter::AH, 4, 5 ).ambush( 13, { 4621112 } ).give( Counter::BH, 1 );
    step( 2, Trigger::Range, 4621126 ).count( Counter::AH, 4, 6 ).ambush( 14, { 4621113 } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 2003647, { dialogue( 25, NONE ) } ).withoutProgress();
    step( 3, Trigger::UseItem, 2003647 ).count( Counter::AL, 1, 1 ).spend( Counter::BH );
    step( SeqFinish, Trigger::Talk, 1005929, { rewards( 29 ) } );
  }
};

EXPOSE_SCRIPT( BanKob206 );
