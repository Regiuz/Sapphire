#include "quest/QuestRoute.h"

using namespace Sapphire;

// Bigger Fish to Fry
class ClsFsh051 : public ScriptAPI::QuestRoute
{
public:
  ClsFsh051() : QuestRoute( 66645 )
  {
    step( 0, Trigger::Talk, 1000857, { prompt( 0 ), dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1000857, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 4874, 3 } } );
  }
};

EXPOSE_SCRIPT( ClsFsh051 );
