#include "quest/QuestRoute.h"

using namespace Sapphire;

// My First Needle
class ClsWvr021 : public ScriptAPI::QuestRoute
{
public:
  ClsWvr021() : QuestRoute( 66071 )
  {
    step( 0, Trigger::Talk, 1003818, { prompt( 0 ) } );
    step( SeqFinish, Trigger::Talk, 1003818, { prompt( 1 ), rewards( 2 ) } ).deliver( { { 5333, 1 } } );
  }
};

EXPOSE_SCRIPT( ClsWvr021 );
