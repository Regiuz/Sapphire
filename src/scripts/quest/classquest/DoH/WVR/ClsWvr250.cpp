#include "quest/QuestRoute.h"

using namespace Sapphire;

// That Velveteen Dress
class ClsWvr250 : public ScriptAPI::QuestRoute
{
public:
  ClsWvr250() : QuestRoute( 66128 )
  {
    step( 0, Trigger::Talk, 1003818, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 1003821, { dialogue( 1 ) } ).count( Counter::AL, 1, 1 );
    step( 1, Trigger::Talk, 1003823, { dialogue( 2 ) } ).count( Counter::BH, 1, 2 );
    step( 2, Trigger::Talk, 1003818, { dialogue( 4 ) } );
    step( SeqFinish, Trigger::Talk, 1003818, { prompt( 10 ), rewards( 11 ) } ).deliver( { { 5326, 1, true } } );
  }
};

EXPOSE_SCRIPT( ClsWvr250 );
