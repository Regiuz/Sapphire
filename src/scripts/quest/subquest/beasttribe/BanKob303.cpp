#include "quest/QuestRoute.h"

using namespace Sapphire;

// Glutton for Punishment
class BanKob303 : public ScriptAPI::QuestRoute
{
public:
  BanKob303() : QuestRoute( 66902 )
  {
    step( 0, Trigger::Talk, 1005930, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003697, { dialogue( 2, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003697 ).count( Counter::AH, 3, 1 ).collect( Counter::DL ).give( Counter::BH, 3 ).spend( Counter::EH ).ambush( 9, { 4622432 } );
    step( 1, Trigger::Talk, 2003698, { dialogue( 6, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003698 ).count( Counter::AH, 3, 2 ).collect( Counter::DL ).give( Counter::BH, 3 ).spend( Counter::EH ).ambush( 10, { 4622433 } );
    step( 1, Trigger::Talk, 2003699, { dialogue( 10, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003699 ).count( Counter::AH, 3, 3 ).collect( Counter::DL ).give( Counter::BH, 3 ).spend( Counter::EH ).ambush( 11, { 4622434 } );
    step( 1, Trigger::Talk, 2003700, { dialogue( 14, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003700 ).count( Counter::AH, 3, 4 ).collect( Counter::DL ).give( Counter::BH, 3 ).spend( Counter::EH ).ambush( 12, { 4622435 } );
    step( 1, Trigger::Talk, 2003701, { dialogue( 18, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003701 ).count( Counter::AH, 3, 5 ).collect( Counter::DL ).give( Counter::BH, 3 ).spend( Counter::EH ).ambush( 13, { 4622436 } );
    step( 1, Trigger::Talk, 2003702, { dialogue( 22, NONE ) } ).withoutProgress();
    step( 1, Trigger::UseItem, 2003702 ).count( Counter::AH, 3, 6 ).collect( Counter::DL ).give( Counter::BH, 3 ).spend( Counter::EH ).ambush( 14, { 4622437 } );
    step( SeqFinish, Trigger::Talk, 1005930, { prompt( 27 ), rewards( 28 ) } );
  }
};

EXPOSE_SCRIPT( BanKob303 );
