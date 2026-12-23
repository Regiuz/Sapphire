#include "quest/QuestRoute.h"

using namespace Sapphire;

// Ravage the Ravagers
class BanAma108 : public ScriptAPI::QuestRoute
{
public:
  BanAma108() : QuestRoute( 66765 )
  {
    step( 0, Trigger::Talk, 1005550, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2002992 ).interact( 50 ).count( Counter::AH, 3, 1 ).ambush( 9, { 4510739 } ).collect( Counter::DL ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2002993 ).interact( 50 ).count( Counter::AH, 3, 2 ).ambush( 10, { 4510760 } ).collect( Counter::DL ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2002994 ).interact( 50 ).count( Counter::AH, 3, 3 ).ambush( 11, { 4510762 } ).collect( Counter::DL ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2002995 ).interact( 50 ).count( Counter::AH, 3, 4 ).ambush( 12, { 4510764 } ).collect( Counter::DL ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2002996 ).interact( 50 ).count( Counter::AH, 3, 5 ).ambush( 13, { 4510765 } ).collect( Counter::DL ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003013 ).interact( 50 ).count( Counter::AH, 3, 6 ).ambush( 14, { 4512279 } ).collect( Counter::DL ).give( Counter::EH, 3 );
    step( 2, Trigger::Talk, 2002987, { dialogue( 15, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002987 ).count( Counter::AH, 3, 1 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2002988, { dialogue( 17, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002988 ).count( Counter::AH, 3, 2 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2002989, { dialogue( 19, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002989 ).count( Counter::AH, 3, 3 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2002990, { dialogue( 21, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002990 ).count( Counter::AH, 3, 4 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2002991, { dialogue( 23, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2002991 ).count( Counter::AH, 3, 5 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003010, { dialogue( 30, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003010 ).count( Counter::AH, 3, 6 ).spend( Counter::EH );
    step( 2, Trigger::Talk, 2003011, { dialogue( 33, NONE ) } ).withoutProgress();
    step( 2, Trigger::UseItem, 2003011 ).count( Counter::AH, 3, 7 ).spend( Counter::EH );
    step( SeqFinish, Trigger::Talk, 1005550, { rewards( 37 ) } );
  }
};

EXPOSE_SCRIPT( BanAma108 );
