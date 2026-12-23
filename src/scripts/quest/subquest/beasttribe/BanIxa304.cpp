#include "IxalQuest.h"

using namespace Sapphire;

// Simply the Biast
class BanIxa304 : public ScriptAPI::IxalQuest
{
public:
  BanIxa304() : IxalQuest( 67053 )
  {
    step( 0, Trigger::Talk, 1009213, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Kill, 191 ).when( 788 ).count( Counter::BL, 1 ).give( Counter::BH, 1 ).give( Counter::BL, 1 );
    step( 2, Trigger::Talk, 1009219, { prompt( 3 ), dialogue( 4 ) } );
    delivery( SeqFinish, 1009213, { prompt( 6 ), rewards( 7 ) }, 8103 );
  }
};

EXPOSE_SCRIPT( BanIxa304 );
