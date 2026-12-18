#include "quest/QuestRoute.h"

using namespace Sapphire;

// To Siege or Not to Siege
class HeaVna301 : public ScriptAPI::QuestRoute
{
public:
  HeaVna301() : QuestRoute( 67138 )
  {
    step( 0, Trigger::Talk, 1013038, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1014644, { dialogue( 4 ) } ).travel( 433, 5912489 );
    step( 2, Trigger::Territory, 433, { dialogue( 14 ) } );
    step( SeqFinish, Trigger::Talk, 1012579, { rewards( 18 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna301 );
