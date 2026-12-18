#include "quest/QuestRoute.h"

using namespace Sapphire;

// Dodo It Yourself
class ClsCul101 : public ScriptAPI::QuestRoute
{
public:
  ClsCul101() : QuestRoute( 65793 )
  {
    step( 0, Trigger::Talk, 1000947, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1000950, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 4640, 2 } } );
  }
};

EXPOSE_SCRIPT( ClsCul101 );
