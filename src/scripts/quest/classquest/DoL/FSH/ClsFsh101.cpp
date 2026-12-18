#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Princess and the Fish
class ClsFsh101 : public ScriptAPI::QuestRoute
{
public:
  ClsFsh101() : QuestRoute( 66646 )
  {
    step( 0, Trigger::Talk, 1000857, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1000857, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 4930, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsFsh101 );
