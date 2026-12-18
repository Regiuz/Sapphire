#include "quest/QuestRoute.h"

using namespace Sapphire;

// Not-so-evil Dead
class FesHlw021 : public ScriptAPI::QuestRoute
{
public:
  FesHlw021() : QuestRoute( 66707 )
  {
    step( 0, Trigger::Talk, 1005486, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1005487, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesHlw021 );
