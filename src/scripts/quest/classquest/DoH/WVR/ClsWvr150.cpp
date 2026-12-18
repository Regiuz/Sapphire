#include "quest/QuestRoute.h"

using namespace Sapphire;

// Practical Needs
class ClsWvr150 : public ScriptAPI::QuestRoute
{
public:
  ClsWvr150() : QuestRoute( 66126 )
  {
    step( 0, Trigger::Talk, 1003818, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1003819, { dialogue( 1 ) } );
    step( SeqFinish, Trigger::Talk, 1003818, { prompt( 2 ), rewards( 3 ) } ).deliver( { { 2670, 1 }, { 3322, 1 } } );
  }
};

EXPOSE_SCRIPT( ClsWvr150 );
