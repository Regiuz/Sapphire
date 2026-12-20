#include "quest/QuestRoute.h"

using namespace Sapphire;

// My First Skillet
class ClsCul021 : public ScriptAPI::QuestRoute
{
public:
  ClsCul021() : QuestRoute( 65790 )
  {
    step( 0, Trigger::Talk, 1000947, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1000947, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 4849, 1 } } );
  }
};

EXPOSE_SCRIPT( ClsCul021 );
