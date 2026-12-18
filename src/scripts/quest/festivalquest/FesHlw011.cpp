#include "quest/QuestRoute.h"

using namespace Sapphire;

// Not-so-evil Dead
class FesHlw011 : public ScriptAPI::QuestRoute
{
public:
  FesHlw011() : QuestRoute( 66703 )
  {
    step( 0, Trigger::Talk, 1005471, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1005472, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesHlw011 );
