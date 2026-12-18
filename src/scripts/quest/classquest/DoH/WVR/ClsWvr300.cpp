#include "quest/QuestRoute.h"

using namespace Sapphire;

// Miner on a Mission
class ClsWvr300 : public ScriptAPI::QuestRoute
{
public:
  ClsWvr300() : QuestRoute( 66129 )
  {
    step( 0, Trigger::Talk, 1003818, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1003826, { dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1003818, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 3823, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsWvr300 );
