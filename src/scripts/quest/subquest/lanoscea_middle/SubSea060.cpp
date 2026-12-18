#include "quest/QuestRoute.h"

using namespace Sapphire;

// The Time Is Ripe
class SubSea060 : public ScriptAPI::QuestRoute
{
public:
  SubSea060() : QuestRoute( 66008 )
  {
    step( 0, Trigger::Talk, 1002628, { prompt( 0 ) } );
    step( 1, Trigger::Talk, 2001249 )
      .interact( 31 )
      .count( Counter::AH, 3, 1 )
      .ambush( 1, { 3930119 } )
      .give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2001250 )
      .interact( 31 )
      .count( Counter::AH, 3, 2 )
      .ambush( 2, { 3930282 } )
      .give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2001251 )
      .interact( 31 )
      .count( Counter::AH, 3, 3 )
      .ambush( 3, { 3930287 } )
      .give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2001252 ).interact( 31 ).count( Counter::AH, 3, 4 ).give( Counter::BH, 3 );
    step( 1, Trigger::Talk, 2001253 ).interact( 31 ).count( Counter::AH, 3, 5 ).give( Counter::BH, 3 );
    step( SeqFinish, Trigger::Talk, 1002628, { prompt( 16 ), rewards( 17 ) } );
  }
};

EXPOSE_SCRIPT( SubSea060 );
