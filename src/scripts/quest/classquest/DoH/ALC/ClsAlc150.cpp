#include "quest/QuestRoute.h"

using namespace Sapphire;

// For Fair Love
class ClsAlc150 : public ScriptAPI::QuestRoute
{
public:
  ClsAlc150() : QuestRoute( 66117 )
  {
    step( 0, Trigger::Talk, 1002299, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1002299, { prompt( 1 ), dialogue( 2 ) } ).deliver( { { 4597, 1 }, { 4595, 1 } }, true );
    step( 2, Trigger::Talk, 1003926, { prompt( 4 ), dialogue( 5 ) } ).deliver( { { 4597, 1 }, { 4595, 1 } } );
    step( SeqFinish, Trigger::Talk, 1002299, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( ClsAlc150 );
