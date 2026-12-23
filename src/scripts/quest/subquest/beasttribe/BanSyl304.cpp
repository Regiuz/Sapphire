#include "quest/QuestRoute.h"

using namespace Sapphire;

// No Root for You
class BanSyl304 : public ScriptAPI::QuestRoute
{
public:
  BanSyl304() : QuestRoute( 66816 )
  {
    step( 0, Trigger::Talk, 1005563, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::EH, 3 );
    step( 1, Trigger::UseItem, 1008422 ).count( Counter::AH, 3, 1 ).ambush( 9, { 4593311 } ).spend( Counter::EH );
    step( 1, Trigger::UseItem, 1008423 ).count( Counter::AH, 3, 2 ).ambush( 10, { 4593312 } ).spend( Counter::EH );
    step( 1, Trigger::UseItem, 1008424 ).count( Counter::AH, 3, 3 ).ambush( 11, { 4593313 } ).spend( Counter::EH );
    step( 1, Trigger::UseItem, 1008310 ).count( Counter::AH, 3, 4 ).ambush( 12, { 4551951 } ).spend( Counter::EH );
    step( 1, Trigger::UseItem, 1008311 ).count( Counter::AH, 3, 5 ).ambush( 13, { 4551952 } ).spend( Counter::EH );
    step( 1, Trigger::UseItem, 1008312 ).count( Counter::AH, 3, 6 ).ambush( 14, { 4551953 } ).spend( Counter::EH );
    step( 1, Trigger::UseItem, 1008313 ).count( Counter::AH, 3, 7 ).ambush( 15, { 4551946 } ).spend( Counter::EH );
    step( SeqFinish, Trigger::Talk, 1005563, { rewards( 17 ) } );
  }
};

EXPOSE_SCRIPT( BanSyl304 );
