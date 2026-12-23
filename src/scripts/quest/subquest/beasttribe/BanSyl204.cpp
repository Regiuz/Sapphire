#include "quest/QuestRoute.h"

using namespace Sapphire;

// Milkroot in Moderation
class BanSyl204 : public ScriptAPI::QuestRoute
{
public:
  BanSyl204() : QuestRoute( 66806 )
  {
    step( 0, Trigger::Talk, 1005562, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003380 ).interact( 50 ).count( Counter::AH, 3, 1 ).ambush( 9, { 4573001 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003381 ).interact( 50 ).count( Counter::AH, 3, 2 ).ambush( 10, { 4573002 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003382 ).interact( 50 ).count( Counter::AH, 3, 3 ).ambush( 11, { 4573003 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003383 ).interact( 50 ).count( Counter::AH, 3, 4 ).ambush( 12, { 4573004 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003384 ).interact( 50 ).count( Counter::AH, 3, 5 ).ambush( 13, { 4573005 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003385 ).interact( 50 ).count( Counter::AH, 3, 6 ).ambush( 14, { 4573006 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003386 ).interact( 50 ).count( Counter::AH, 3, 7 ).ambush( 15, { 4573007 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( SeqFinish, Trigger::Talk, 1005562, { rewards( 31 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl204 );
