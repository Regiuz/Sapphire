#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Treat of Trout
class ClsCul051 : public ScriptAPI::QuestRoute
{
public:
  ClsCul051() : QuestRoute( 65791 )
  {
    step( 0, Trigger::Talk, 1000947, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1000950, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 4660, 1 } } );
  }
};

EXPOSE_SCRIPT( ClsCul051 );
