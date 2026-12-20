#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Promising Prospect
class GaiUsc108 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc108() : QuestRoute( 66495 )
  {
    step( 0, Trigger::Talk, 1006493, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006497, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc108 );
