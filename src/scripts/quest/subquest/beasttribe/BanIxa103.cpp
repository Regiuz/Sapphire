#include "IxalQuest.h"

using namespace Sapphire;

// Keeping Up Appearances
class BanIxa103 : public ScriptAPI::IxalQuest
{
public:
  BanIxa103() : IxalQuest( 67032 )
  {
    step( 0, Trigger::Talk, 1009211, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2004456 ).interact( 1 ).count( Counter::AH, 1 ).ambush( 1, { 4890812 } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2004457 ).interact( 1 ).count( Counter::AH, 1 ).ambush( 2, { 4890813 } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2004458 ).interact( 1 ).count( Counter::AH, 1 ).ambush( 3, { 4890814 } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2004459 ).interact( 1 ).count( Counter::AH, 1 ).ambush( 4, { 4890815 } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1009217, { prompt( 23 ), dialogue( 24 ) } );
    delivery( SeqFinish, 1009211, { prompt( 30 ), rewards( 31 ) }, 8093 );
  }
};

EXPOSE_SCRIPT( BanIxa103 );
