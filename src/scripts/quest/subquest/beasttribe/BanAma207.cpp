#include "quest/QuestRoute.h"

using namespace Sapphire;

// Douse Them While They're Down
class BanAma207 : public ScriptAPI::QuestRoute
{
public:
  BanAma207() : QuestRoute( 66774 )
  {
    step( 0, Trigger::Talk, 1005551, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::EH, 3 );
    step( 1, Trigger::Talk, 2003189 ).interact( 50 ).count( Counter::AH, 3, 1 ).ambush( 9, { 4572963 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003192 ).interact( 50 ).count( Counter::AH, 3, 2 ).ambush( 10, { 4572966 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003193 ).interact( 50 ).count( Counter::AH, 3, 3 ).ambush( 11, { 4572967 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003194 ).interact( 50 ).count( Counter::AH, 3, 4 ).ambush( 12, { 4572968 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003195 ).interact( 50 ).count( Counter::AH, 3, 5 ).ambush( 13, { 4572969 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003190 ).interact( 50 ).count( Counter::AH, 3, 6 ).ambush( 14, { 4572964 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( 1, Trigger::Talk, 2003191 ).interact( 50 ).count( Counter::AH, 3, 7 ).ambush( 15, { 4572965 } ).weakenBeforeItem( Counter::EH ).spend( Counter::EH );
    step( SeqFinish, Trigger::Talk, 1005551, { rewards( 31 ) } );
  }
};

EXPOSE_SCRIPT( BanAma207 );
