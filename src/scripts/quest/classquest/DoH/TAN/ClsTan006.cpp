#include "quest/QuestRoute.h"

using namespace Sapphire;

// Toadskins of the Father
class ClsTan006 : public ScriptAPI::QuestRoute
{
public:
  ClsTan006() : QuestRoute( 65597 )
  {
    step( 0, Trigger::Talk, 1000691, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1000170, { dialogue( 1 ) } );
    step( 2, Trigger::Talk, 1000691, { dialogue( 2 ) } );
    step( 3, Trigger::Talk, 1000691, { prompt( 4 ), dialogue( 5 ) } ).deliver( { { 3100, 1, true } }, true );
    step( 4, Trigger::Talk, 1000170, { prompt( 7 ), dialogue( 8 ) } ).deliver( { { 3100, 1, true } } );
    step( SeqFinish, Trigger::Talk, 1000691, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( ClsTan006 );
