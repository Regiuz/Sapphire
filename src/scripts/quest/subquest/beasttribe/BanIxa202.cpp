#include "IxalQuest.h"

using namespace Sapphire;

// Of Rodents and Rigging
class BanIxa202 : public ScriptAPI::IxalQuest
{
public:
  BanIxa202() : IxalQuest( 67041 )
  {
    step( 0, Trigger::Talk, 1009212, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 2004464 ).interact( 32 ).ambush( 1, { 4890861 } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1009218, { prompt( 6 ), dialogue( 7 ) } );
    delivery( SeqFinish, 1009212, { prompt( 12 ), rewards( 13 ) }, 8096 );
  }
};

EXPOSE_SCRIPT( BanIxa202 );
