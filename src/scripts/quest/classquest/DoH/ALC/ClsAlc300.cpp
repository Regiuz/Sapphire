#include "quest/QuestRoute.h"

using namespace Sapphire;

// Baleful Brews
class ClsAlc300 : public ScriptAPI::QuestRoute
{
public:
  ClsAlc300() : QuestRoute( 66120 )
  {
    step( 0, Trigger::Talk, 1002299, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1002299, { prompt( 1 ), dialogue( 2 ) } ).deliver( { { 4575, 3, true } }, true );
    step( 2, Trigger::Talk, 1003927, { prompt( 4 ), dialogue( 5 ) } ).deliver( { { 4575, 3, true } } );
    step( SeqFinish, Trigger::Talk, 1002299, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( ClsAlc300 );
