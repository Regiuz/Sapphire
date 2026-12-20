#include "quest/QuestRoute.h"

using namespace Sapphire;

// An Ill-conceived Venture
class SubCts811 : public ScriptAPI::QuestRoute
{
public:
  SubCts811() : QuestRoute( 66968 )
  {
    step( 0, Trigger::Talk, 1008950, { prompt( 0 ), dialogue( 1 ) } );
    step( 1, Trigger::Talk, 1008951, { dialogue( 4 ) } ).ambush( 1, { 4696192, 4696193 } ).guardedBy( 4696194 ).interact( 39 );
    step( SeqFinish, Trigger::Talk, 1000233, { rewards( 10 ) } );
  }
};

EXPOSE_SCRIPT( SubCts811 );
