#include "quest/QuestRoute.h"

using namespace Sapphire;

// All the Little Ladies (Gridania)
class FesPdy001 : public ScriptAPI::QuestRoute
{
public:
  FesPdy001() : QuestRoute( 66838 )
  {
    step( 0, Trigger::Talk, 1005895, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1004093, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesPdy001 );
