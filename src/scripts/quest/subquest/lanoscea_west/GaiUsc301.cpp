#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Curious Case of Giggity
class GaiUsc301 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc301() : QuestRoute( 66504 )
  {
    step( 0, Trigger::Talk, 1006497, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1006710, { dialogue( 2 ) } );
    step( SeqFinish, Trigger::Talk, 1000580, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc301 );
