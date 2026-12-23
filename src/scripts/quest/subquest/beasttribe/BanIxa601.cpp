#include "IxalQuest.h"

using namespace Sapphire;

// West for Fishing
class BanIxa601 : public ScriptAPI::IxalQuest
{
public:
  BanIxa601() : IxalQuest( 67056 )
  {
    step( 0, Trigger::Talk, 1009216, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1009216, { dialogue( 2 ) } ).withoutProgress();
    step( 2, Trigger::Talk, 1009645, { prompt( 3 ), dialogue( 4 ) } ).give( Counter::BH, 1 );
    step( 3, Trigger::Talk, 1009221, { prompt( 6 ), dialogue( 7 ) } );
    delivery( SeqFinish, 1009216, { prompt( 10 ), rewards( 11 ) }, 8120 );
  }
};

EXPOSE_SCRIPT( BanIxa601 );
