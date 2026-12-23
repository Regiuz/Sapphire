#include "IxalQuest.h"

using namespace Sapphire;

// Gyrodriven
class BanIxa201 : public ScriptAPI::IxalQuest
{
public:
  BanIxa201() : IxalQuest( 67040 )
  {
    step( 0, Trigger::Talk, 1009212, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2004460 ).interact( 1 ).count( Counter::AH, 1 ).ambush( 1, { 4890855 } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2004461 ).interact( 1 ).count( Counter::AH, 1 ).ambush( 2, { 4890856 } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 2004462 ).interact( 1 ).count( Counter::AH, 1 ).ambush( 3, { 4890857 } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1009218, { prompt( 18 ), dialogue( 19 ) } );
    delivery( SeqFinish, 1009212, { prompt( 24 ), rewards( 25 ) }, 8095 );
  }
};

EXPOSE_SCRIPT( BanIxa201 );
