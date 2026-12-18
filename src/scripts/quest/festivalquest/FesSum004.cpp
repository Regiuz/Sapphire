#include "quest/QuestRoute.h"

using namespace Sapphire;

// Drench It! Moonfire Faire
class FesSum004 : public ScriptAPI::QuestRoute
{
public:
  FesSum004() : QuestRoute( 67073 )
  {
    step( 0, Trigger::Talk, 1009242, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1009248, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesSum004 );
