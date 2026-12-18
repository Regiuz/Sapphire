#include "quest/QuestRoute.h"

using namespace Sapphire;

// Death from Above
class GaiUsa708 : public ScriptAPI::QuestRoute
{
public:
  GaiUsa708() : QuestRoute( 66317 )
  {
    step( 0, Trigger::Talk, 1006227, { prompt( 0 ), dialogue( 1 ) } ).give( Counter::CH, 1 );
    step( 1, Trigger::UseItem, 2002549 ).count( Counter::BH, 1, 1 ).ambush( 1, { 4284978 } );
    step( 1, Trigger::UseItem, 2002550 ).count( Counter::BL, 1, 2 ).ambush( 2, { 4284980 } );
    step( 1, Trigger::Kill, 57 ).when( 564 ).count( Counter::AL, 4 );
    step( SeqFinish, Trigger::Talk, 1006227, { rewards( 8 ) } );
  }
};

EXPOSE_SCRIPT( GaiUsa708 );
