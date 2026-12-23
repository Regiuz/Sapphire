#include "IxalQuest.h"

using namespace Sapphire;

// Blow, Ye Winds
class BanIxa104 : public ScriptAPI::IxalQuest
{
public:
  BanIxa104() : IxalQuest( 67033 )
  {
    step( 0, Trigger::Talk, 1009211, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Say, 1009633, { dialogue( 2 ) } ).when( 216 ).give( Counter::BH, 1 );
    step( 2, Trigger::Talk, 1009217, { prompt( 5 ), dialogue( 6 ) } );
    delivery( SeqFinish, 1009211, { prompt( 9 ), rewards( 10 ) }, 8094 );
  }
};

EXPOSE_SCRIPT( BanIxa104 );
