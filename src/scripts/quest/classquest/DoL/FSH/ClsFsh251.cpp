#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Game of Cat and Fish
class ClsFsh251 : public ScriptAPI::QuestRoute
{
public:
  ClsFsh251() : QuestRoute( 66649 )
  {
    step( 0, Trigger::Talk, 1000857, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1000857, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 4963, 1 } } );
  }
};

EXPOSE_SCRIPT( ClsFsh251 );
