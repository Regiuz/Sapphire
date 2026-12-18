#include "quest/QuestRoute.h"

using namespace Sapphire;

// Materia Concerns
class ClsWvr200 : public ScriptAPI::QuestRoute
{
public:
  ClsWvr200() : QuestRoute( 66127 )
  {
    step( 0, Trigger::Talk, 1003818, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1003820, { dialogue( 2 ) } );
    step( 2, Trigger::Talk, 1003818, { dialogue( 3 ) } );
    step( SeqFinish, Trigger::Talk, 1003818, { prompt( 5 ), rewards( 6 ) } ).deliver( { { 3039, 1, false, true } } );
  }
};

EXPOSE_SCRIPT( ClsWvr200 );
