#include "quest/QuestRoute.h"

using namespace Sapphire;

// Before They Are Tempered
class BanAma208 : public ScriptAPI::QuestRoute
{
public:
  BanAma208() : QuestRoute( 66775 )
  {
    step( 0, Trigger::Talk, 1005551, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2003111 ).interact( 12 ).count( Counter::AH, 3, 1 ).ambush( 9, { 4521183 } ).collect( Counter::EH ).give( Counter::DL, 3 );
    step( 1, Trigger::Talk, 2003112 ).interact( 12 ).count( Counter::AH, 3, 2 ).ambush( 10, { 4521185 } ).collect( Counter::EH ).give( Counter::DL, 3 );
    step( 1, Trigger::Talk, 2003113 ).interact( 12 ).count( Counter::AH, 3, 3 ).ambush( 11, { 4521187 } ).collect( Counter::EH ).give( Counter::DL, 3 );
    step( 1, Trigger::Talk, 2003114 ).interact( 12 ).count( Counter::AH, 3, 4 ).ambush( 12, { 4521189 } ).collect( Counter::EH ).give( Counter::DL, 3 );
    step( 1, Trigger::Talk, 2003115 ).interact( 12 ).count( Counter::AH, 3, 5 ).ambush( 13, { 4521215 } ).collect( Counter::EH ).give( Counter::DL, 3 );
    step( 1, Trigger::Talk, 2003116 ).interact( 12 ).count( Counter::AH, 3, 6 ).ambush( 14, { 4521217 } ).collect( Counter::EH ).give( Counter::DL, 3 );
    step( 1, Trigger::Talk, 2003118 ).interact( 12 ).count( Counter::AH, 3, 7 ).ambush( 15, { 4521238 } ).collect( Counter::EH ).give( Counter::DL, 3 );
    step( 2, Trigger::Talk, 2003119, { dialogue( 17, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003119 ).count( Counter::AH, 3, 1 ).spend( Counter::DL );
    step( 2, Trigger::Talk, 2003120, { dialogue( 19, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003120 ).count( Counter::AH, 3, 2 ).spend( Counter::DL );
    step( 2, Trigger::Talk, 2003121, { dialogue( 21, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003121 ).count( Counter::AH, 3, 3 ).spend( Counter::DL );
    step( 2, Trigger::Talk, 2003122, { dialogue( 23, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003122 ).count( Counter::AH, 3, 4 ).spend( Counter::DL );
    step( 2, Trigger::Talk, 2003123, { dialogue( 25, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003123 ).count( Counter::AH, 3, 5 ).spend( Counter::DL );
    step( 2, Trigger::Talk, 2003124, { dialogue( 27, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003124 ).count( Counter::AH, 3, 6 ).spend( Counter::DL );
    step( SeqFinish, Trigger::Talk, 1005551, { rewards( 36 ) } );
  }
};

EXPOSE_SCRIPT( BanAma208 );
