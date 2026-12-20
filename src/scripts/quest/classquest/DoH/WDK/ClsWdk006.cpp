#include "quest/QuestRoute.h"

using namespace Sapphire;

// Between Captain and Conjurer
class ClsWdk006 : public ScriptAPI::QuestRoute
{
public:
  ClsWdk006() : QuestRoute( 65705 )
  {
    step( 0, Trigger::Talk, 1000153, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1000153, { prompt( 1 ), dialogue( 2 ) } ).deliver( { { 2015, 1, true } }, true );
    step( 2, Trigger::Talk, 1000125, { prompt( 3 ), dialogue( 4 ) } ).deliver( { { 2015, 1, true } }, true );
    step( 3, Trigger::Talk, 1000235, { prompt( 5 ), dialogue( 6 ) } ).deliver( { { 2015, 1, true } } );
    step( 4, Trigger::Talk, 1000125, { dialogue( 9 ) } );
    step( SeqFinish, Trigger::Talk, 1000153, { rewards( 11 ) } );
  }
};

EXPOSE_SCRIPT( ClsWdk006 );
