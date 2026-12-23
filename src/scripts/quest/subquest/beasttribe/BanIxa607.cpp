#include "IxalQuest.h"

using namespace Sapphire;

// We Fly High (Squawkin')
class BanIxa607 : public ScriptAPI::IxalQuest
{
public:
  BanIxa607() : IxalQuest( 67104 )
  {
    step( 0, Trigger::Talk, 1009216, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Say, 1009649, { dialogue( 2 ) } ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1009221, { prompt( 5 ), dialogue( 6 ) } );
    delivery( SeqFinish, 1009216, { prompt( 9 ), rewards( 10 ) }, 8127 );
  }
};

EXPOSE_SCRIPT( BanIxa607 );
