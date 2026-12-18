#include "quest/QuestRoute.h"

using namespace Sapphire;

// From on High
class HeaVna107 : public ScriptAPI::QuestRoute
{
public:
  HeaVna107() : QuestRoute( 67122 )
  {
    step( 0, Trigger::Talk, 1011241, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1011903, { prompt( 2 ), dialogue( 3 ) } );
    step( SeqFinish, Trigger::Talk, 1011231, { rewards( 5 ) } );
  }
};

EXPOSE_SCRIPT( HeaVna107 );
