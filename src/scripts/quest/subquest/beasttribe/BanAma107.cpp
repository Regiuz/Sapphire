#include "quest/QuestRoute.h"

using namespace Sapphire;

// Losing One's Tempered
class BanAma107 : public ScriptAPI::QuestRoute
{
public:
  BanAma107() : QuestRoute( 66764 )
  {
    step( 0, Trigger::Talk, 1005550, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003166 ).interact( 50 ).count( Counter::AH, 3, 1 ).ambush( 9, { 4553358 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003167 ).interact( 50 ).count( Counter::AH, 3, 2 ).ambush( 10, { 4553359 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003168 ).interact( 50 ).count( Counter::AH, 3, 3 ).ambush( 11, { 4553360 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003169 ).interact( 50 ).count( Counter::AH, 3, 4 ).ambush( 12, { 4553361 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003170 ).interact( 50 ).count( Counter::AH, 3, 5 ).ambush( 13, { 4553362 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003171 ).interact( 50 ).count( Counter::AH, 3, 6 ).ambush( 14, { 4553363 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003172 ).interact( 50 ).count( Counter::AH, 3, 7 ).ambush( 15, { 4553365 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( SeqFinish, Trigger::Talk, 1005550, { rewards( 31 ) } );
  }
};

EXPOSE_SCRIPT( BanAma107 );
