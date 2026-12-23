#include "quest/QuestRoute.h"

using namespace Sapphire;

// Hatchling Humiliation
class BanAma309 : public ScriptAPI::QuestRoute
{
public:
  BanAma309() : QuestRoute( 66786 )
  {
    step( 0, Trigger::Talk, 1005552, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003213 ).interact( 50 ).count( Counter::AH, 3, 1 ).ambush( 9, { 4572980 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003214 ).interact( 50 ).count( Counter::AH, 3, 2 ).ambush( 10, { 4572981 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003215 ).interact( 50 ).count( Counter::AH, 3, 3 ).ambush( 11, { 4572982 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003216 ).interact( 50 ).count( Counter::AH, 3, 4 ).ambush( 12, { 4572983 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003217 ).interact( 50 ).count( Counter::AH, 3, 5 ).ambush( 13, { 4572984 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003218 ).interact( 50 ).count( Counter::AH, 3, 6 ).ambush( 14, { 4572985 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003219 ).interact( 50 ).count( Counter::AH, 3, 7 ).ambush( 15, { 4572986 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( SeqFinish, Trigger::Talk, 1005552, { rewards( 31 ) } );
  }
};

EXPOSE_SCRIPT( BanAma309 );
