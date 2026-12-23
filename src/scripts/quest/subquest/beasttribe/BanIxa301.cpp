#include "IxalQuest.h"

using namespace Sapphire;

// And Thanks for All the Fish
class BanIxa301 : public ScriptAPI::IxalQuest
{
public:
  BanIxa301() : IxalQuest( 67050 )
  {
    step( 0, Trigger::Talk, 1009213, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1009213, { dialogue( 2 ) } ).withoutProgress();
    step( 2, Trigger::Talk, 1009219, { prompt( 3 ), dialogue( 4 ) } );
    delivery( SeqFinish, 1009213, { prompt( 6 ), rewards( 7 ) }, 8100 );
  }
};

EXPOSE_SCRIPT( BanIxa301 );
