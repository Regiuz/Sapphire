#include "quest/QuestRoute.h"

using namespace Sapphire;

// Claiming the Booty
class GaiUsc708 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc708() : QuestRoute( 66556 )
  {
    step( 0, Trigger::Talk, 1006325, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1003281, { prompt( 2 ), dialogue( 3 ) } );
    step( SeqFinish, Trigger::Talk, 1007487, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc708 );
