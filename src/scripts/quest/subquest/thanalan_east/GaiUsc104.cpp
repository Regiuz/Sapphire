#include "quest/QuestRoute.h"

using namespace Sapphire;

// Sealed with Science
class GaiUsc104 : public ScriptAPI::QuestRoute
{
public:
  GaiUsc104() : QuestRoute( 66491 )
  {
    step( 0, Trigger::Talk, 1006493, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::BH, 1 );
    step( SeqFinish, Trigger::Talk, 1006495, { prompt( 2 ), rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsc104 );
