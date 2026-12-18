#include "quest/QuestRoute.h"

using namespace Sapphire;

// Throw Some Rings on It
class ClsGld101 : public ScriptAPI::QuestRoute
{
public:
  ClsGld101() : QuestRoute( 66149 )
  {
    step( 0, Trigger::Talk, 1004093, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1004093, { prompt( 1 ), dialogue( 2 ) } ).deliver( { { 5086, 12 } }, true );
    step( 2, Trigger::Talk, 1004097, { prompt( 4 ), dialogue( 5 ) } ).deliver( { { 5086, 12 } } );
    step( SeqFinish, Trigger::Talk, 1004093, { rewards( 7 ) } );
  }
};

EXPOSE_SCRIPT( ClsGld101 );
