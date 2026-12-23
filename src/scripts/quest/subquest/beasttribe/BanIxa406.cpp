#include "IxalQuest.h"

using namespace Sapphire;

// Hells-vent on the Heavens
class BanIxa406 : public ScriptAPI::IxalQuest
{
public:
  BanIxa406() : IxalQuest( 67039 )
  {
    step( 0, Trigger::Talk, 1009214, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Kill, 29 ).when( 29 ).count( Counter::BH, 3 ).give( Counter::BH, 3 );
    step( 2, Trigger::Talk, 1008945, { prompt( 3 ), dialogue( 4 ) } );
    delivery( SeqFinish, 1009214, { prompt( 6 ), rewards( 7 ) }, 8110 );
  }
};

EXPOSE_SCRIPT( BanIxa406 );
