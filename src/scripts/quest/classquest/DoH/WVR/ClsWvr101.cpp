#include "quest/QuestRoute.h"

using namespace Sapphire;

// Alternative Applications
class ClsWvr101 : public ScriptAPI::QuestRoute
{
public:
  ClsWvr101() : QuestRoute( 66125 )
  {
    step( 0, Trigger::Talk, 1003818, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1003818, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 5324, 12 } } );
  }
};

EXPOSE_SCRIPT( ClsWvr101 );
