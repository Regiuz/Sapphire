#include "quest/QuestRoute.h"

using namespace Sapphire;

// Not-so-evil Dead
class FesHlw001 : public ScriptAPI::QuestRoute
{
public:
  FesHlw001() : QuestRoute( 66699 )
  {
    step( 0, Trigger::Talk, 1005478, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1005480, { rewards( 2 ) } );
  }
};

EXPOSE_SCRIPT( FesHlw001 );
