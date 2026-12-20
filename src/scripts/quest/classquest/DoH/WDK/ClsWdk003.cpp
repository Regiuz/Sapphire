#include "quest/QuestRoute.h"

using namespace Sapphire;

// A Carpenter in Need
class ClsWdk003 : public ScriptAPI::QuestRoute
{
public:
  ClsWdk003() : QuestRoute( 65677 )
  {
    step( 0, Trigger::Talk, 1000153, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1000149, { dialogue( 1 ) } );
    step( 2, Trigger::Talk, 1000254, { prompt( 2 ), dialogue( 3 ) } ).count( Counter::AL, 1, 1 ).deliver( { { 1823, 1 } } );
    step( 2, Trigger::Talk, 1000200, { prompt( 5 ), dialogue( 6 ) } ).count( Counter::BH, 1, 2 ).deliver( { { 1895, 1 } } );
    step( SeqFinish, Trigger::Talk, 1000153, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( ClsWdk003 );
