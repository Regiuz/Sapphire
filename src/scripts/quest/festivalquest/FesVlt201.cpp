#include "quest/QuestRoute.h"

using namespace Sapphire;

// What Is Love
class FesVlt201 : public ScriptAPI::QuestRoute
{
public:
  FesVlt201() : QuestRoute( 67754 )
  {
    step( 0, Trigger::Talk, 1016434, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1016436, { rewards( 3 ) } );
  }
};

EXPOSE_SCRIPT( FesVlt201 );
