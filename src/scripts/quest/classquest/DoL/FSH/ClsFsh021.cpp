#include "quest/QuestRoute.h"

using namespace Sapphire;

// My First Fishing Rod
class ClsFsh021 : public ScriptAPI::QuestRoute
{
public:
  ClsFsh021() : QuestRoute( 66644 )
  {
    step( 0, Trigger::Talk, 1000857, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1000857, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 4870, 5 } } );
  }
};

EXPOSE_SCRIPT( ClsFsh021 );
