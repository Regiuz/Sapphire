#include "quest/QuestRoute.h"

using namespace Sapphire;

// Dropping Out
class GaiUsc508 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc508() : QuestRoute( 66532 )
  {
    step( 0, Trigger::Talk, 1006545, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( 1, Trigger::Talk, 1006726, { prompt( 2 ), dialogue( 3 ) } );
    step( SeqFinish, Trigger::Talk, 1006677, { rewards( 4 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc508 );
