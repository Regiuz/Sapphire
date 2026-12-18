#include "quest/QuestRoute.h"

using namespace Sapphire;

// Aligning the Stars
class FesPdy201 : public ScriptAPI::QuestRoute
{
public:
  FesPdy201() : QuestRoute( 67757 )
  {
    step( 0, Trigger::Talk, 1016354, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1016356, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesPdy201 );
