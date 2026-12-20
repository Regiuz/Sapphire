#include "quest/QuestRoute.h"

using namespace Sapphire;

// My First Saw
class ClsWdk100 : public ScriptAPI::QuestRoute
{
public:
  ClsWdk100() : QuestRoute( 65741 )
  {
    step( 0, Trigger::Talk, 1000153, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1000153, { prompt( 1 ), rewards( 100 ) } ).deliver( { { 5361, 1 } } );
  }
};

EXPOSE_SCRIPT( ClsWdk100 );
